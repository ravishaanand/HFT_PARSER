#include <websocketpp/config/asio_client.hpp>
#include <websocketpp/client.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <openssl/hmac.h>
#include <openssl/sha.h>
#include <ctime>
#include <sstream>
#include <nlohmann/json.hpp>

typedef websocketpp::client<websocketpp::config::asio_tls_client> client;
typedef websocketpp::lib::shared_ptr<websocketpp::lib::asio::ssl::context> context_ptr;

using websocketpp::lib::placeholders::_1;
using websocketpp::lib::placeholders::_2;
using websocketpp::lib::bind;
using json = nlohmann::json;

const std::string api_key = "M1pzZHJOVIB6AUv73r8XOjDb";
const std::string api_secret = "PI7liStWVcpib3gPFLWYwzi7QDUecog9xxNry5Swet8tB_ln";

// Utility function to get current timestamp in seconds (nonce)
std::string get_nonce() {
    return std::to_string(std::time(nullptr)+3600);
}

// Function to create an HMAC-SHA256 signature
std::string create_signature(const std::string& secret, const std::string& message) {
    unsigned char* result;
    static unsigned int len = 32;
    result = (unsigned char*)malloc(sizeof(char) * len);

    HMAC_CTX* ctx = HMAC_CTX_new();
    HMAC_Init_ex(ctx, secret.c_str(), secret.length(), EVP_sha256(), NULL);
    HMAC_Update(ctx, (unsigned char*)message.c_str(), message.length());
    HMAC_Final(ctx, result, &len);
    HMAC_CTX_free(ctx);

    std::stringstream ss;
    for (unsigned int i = 0; i < len; i++) {
        ss << std::hex << (int)result[i];
    }
    free(result);
    return ss.str();
}

// Function to create an authentication payload using nlohmann::json
std::string create_auth_payload() {
    std::string nonce = get_nonce();
    std::string signature_message = "GET/realtime" + nonce;

    // Generate the signature using API secret
    std::string signature = create_signature(api_secret, signature_message);

    // Prepare JSON payload for authentication
    json auth_message;
    auth_message["op"] = "authKeyExpires";
    auth_message["args"] = { api_key, nonce, signature };

    return auth_message.dump();
}

// Function to create a subscription payload for channels like orderBookL2 using nlohmann::json
std::string create_subscription_payload(const std::vector<std::string>& channels) {
    json root;
    root["op"] = "subscribe";
    root["args"] = channels;

    return root.dump();
}

void on_open(websocketpp::connection_hdl hdl, client* c, const std::vector<std::string>& channels) {
    std::cout << "WebSocket connection opened!" << std::endl;
    websocketpp::lib::error_code ec;
    client::connection_ptr con = c->get_con_from_hdl(hdl, ec);

    if (ec) {
        std::cout << "Failed to get connection pointer: " << ec.message() << std::endl;
        return;
    }

    // Step 1: Authenticate
    std::string auth_payload = create_auth_payload();
    std::cout << "Sending auth payload: " << auth_payload << std::endl;
    c->send(con, auth_payload, websocketpp::frame::opcode::text);

    // Step 2: After a successful authentication, subscribe to channels
    std::string subscription_payload = create_subscription_payload(channels);
    std::cout << "Sending subscription payload: " << subscription_payload << std::endl;
    c->send(con, subscription_payload, websocketpp::frame::opcode::text);
}

void on_message(websocketpp::connection_hdl, client::message_ptr msg) {
    std::cout << "Received message: " << msg->get_payload() << std::endl;
}

void on_fail(websocketpp::connection_hdl hdl) {
    std::cout << "WebSocket connection failed!" << std::endl;
}

void on_close(websocketpp::connection_hdl hdl) {
    std::cout << "WebSocket connection closed!" << std::endl;
}

context_ptr on_tls_init(const char * hostname, websocketpp::connection_hdl) {
    context_ptr ctx = websocketpp::lib::make_shared<boost::asio::ssl::context>(boost::asio::ssl::context::sslv23);
    try {
        ctx->set_options(boost::asio::ssl::context::default_workarounds |
                         boost::asio::ssl::context::no_sslv2 |
                         boost::asio::ssl::context::no_sslv3 |
                         boost::asio::ssl::context::single_dh_use);
    } catch (std::exception& e) {
        std::cout << "TLS Initialization Error: " << e.what() << std::endl;
    }

    return ctx;
}


int main(int argc, char* argv[]) {
    client c;
    std::string hostname = "testnet.bitmex.com";
    std::string uri = "wss://" + hostname + "/realtime";

    // Define the list of subscriptions to be made automatically
    std::vector<std::string> DEFAULT_SUBS = {
        "execution",
        "instrument",
        "margin",
        "order",
        "orderBookL2",
        "position",
        "quote",
        "trade"
    };

    try {
        // Set up WebSocketPP client logging
        c.set_access_channels(websocketpp::log::alevel::all);
        c.clear_access_channels(websocketpp::log::alevel::frame_payload);
        c.set_error_channels(websocketpp::log::elevel::all);
        c.init_asio();

        // Define message handlers
        c.set_message_handler(&on_message);
        c.set_tls_init_handler(bind(&on_tls_init, hostname.c_str(), ::_1));

        // Handlers for open, fail, and close events
        c.set_open_handler(bind(&on_open, ::_1, &c, DEFAULT_SUBS)); // Pass DEFAULT_SUBS here
        c.set_fail_handler(bind(&on_fail, ::_1));
        c.set_close_handler(bind(&on_close, ::_1));

        // Establish WebSocket connection
        websocketpp::lib::error_code ec;
        client::connection_ptr con = c.get_connection(uri, ec);
        if (ec) {
            std::cout << "Could not create connection because: " << ec.message() << std::endl;
            return 0;
        }

        // Connect and run WebSocket client
        c.connect(con);
        c.run();
    } catch (websocketpp::exception const & e) {
        std::cout << "WebSocket Exception: " << e.what() << std::endl;
    }

    return 0;
}