#include <boost/asio.hpp>
#include <iostream>
#include <memory>
#include <string>

struct TCPProtocol {};
struct UDPProtocol {};

struct NSE {};
struct NYSE {};

template <typename Exchange, typename Protocol>
class ExchangeConnection : public std::enable_shared_from_this<ExchangeConnection<Exchange, Protocol>>
{
public:
    ExchangeConnection(boost::asio::io_context& io_context, const std::string& host, const std::string& port)
        : io_context_(io_context), resolver_(io_context), socket_(io_context)
    {
        connect(host, port);
    }

    void start()
    {
        doRead();
    }

    void sendMessage(const std::string& message)
    {
        if constexpr (std::is_same_v<Protocol, UDPProtocol>)
        {
            socket_.send_to(boost::asio::buffer(message), udp_endpoint_);
        }
        else
        {
            std::cerr << "SendMessage is only supported for UDP protocol." << std::endl;
        }
    }

private:
    void connect(const std::string& host, const std::string& port)
    {
        auto self = this->shared_from_this();
        
        if constexpr (std::is_same_v<Protocol, TCPProtocol>)
        {
            using tcp = boost::asio::ip::tcp;
            resolver_ = tcp::resolver(io_context_);
            socket_ = tcp::socket(io_context_);
            
            resolver_.async_resolve(host, port, [this, self](const boost::system::error_code& ec, auto endpoints) {
                if (!ec)
                {
                    auto start_time = std::chrono::high_resolution_clock::now();
                    boost::asio::async_connect(socket_, endpoints, [this, self, start_time](const boost::system::error_code& ec, const auto&) {
                        if (!ec)
                        {
                            auto end_time = std::chrono::high_resolution_clock::now();
                            auto latency = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time).count();
                            std::cout << "Connected to " << typeid(Exchange).name() << " via TCP, connection latency: " << latency << " ns\n";
                            start();
                        }
                        else
                        {
                            std::cerr << "TCP Connect error: " << ec.message() << std::endl;
                        }
                    });
                }
                else
                {
                    std::cerr << "TCP Resolve error: " << ec.message() << std::endl;
                }
            });
        }
        else if constexpr (std::is_same_v<Protocol, UDPProtocol>)
        {
            using udp = boost::asio::ip::udp;
            resolver_ = udp::resolver(io_context_);
            socket_ = udp::socket(io_context_);
            
            udp::resolver::results_type endpoints = resolver_.resolve(udp::v4(), host, port);
            udp_endpoint_ = *endpoints.begin();
            socket_.open(udp::v4());

            std::string request = "Hello, " + std::string(typeid(Exchange).name()) + " via UDP!";
            socket_.send_to(boost::asio::buffer(request), udp_endpoint_);
        }
    }

    void doRead()
    {
        auto self = this->shared_from_this();
        
        if constexpr (std::is_same_v<Protocol, TCPProtocol>)
        {
            socket_.async_read_some(boost::asio::buffer(data_, max_length),
                [this, self](const boost::system::error_code& ec, std::size_t length) {
                    if (!ec)
                    {
                        std::cout.write(data_, length);
                        std::cout << std::endl;
                        doRead();
                    }
                    else
                    {
                        std::cerr << "TCP Read error: " << ec.message() << std::endl;
                    }
                });
        }
        else if constexpr (std::is_same_v<Protocol, UDPProtocol>)
        {
            socket_.async_receive_from(boost::asio::buffer(data_, max_length), udp_endpoint_,
                [this, self](const boost::system::error_code& ec, std::size_t length) {
                    if (!ec)
                    {
                        std::cout.write(data_, length);
                        std::cout << std::endl;
                        doRead();
                    }
                    else
                    {
                        std::cerr << "UDP Read error: " << ec.message() << std::endl;
                    }
                });
        }
    }

    boost::asio::io_context& io_context_;
    using SocketType = std::conditional_t<std::is_same_v<Protocol, TCPProtocol>, boost::asio::ip::tcp::socket, boost::asio::ip::udp::socket>;
    using ResolverType = std::conditional_t<std::is_same_v<Protocol, TCPProtocol>, boost::asio::ip::tcp::resolver, boost::asio::ip::udp::resolver>;

    ResolverType resolver_;
    SocketType socket_;
    boost::asio::ip::udp::endpoint udp_endpoint_;
    enum { max_length = 1024 };
    char data_[max_length];
};

class Sender
{
public:
    Sender(boost::asio::io_context& io_context, const std::string& host, const std::string& port)
        : connection_(std::make_shared<ExchangeConnection<NSE, UDPProtocol>>(io_context, host, port))
    {
    }

    void sendMessage(const std::string& message)
    {
        connection_->sendMessage(message);
    }

private:
    std::shared_ptr<ExchangeConnection<NSE, UDPProtocol>> connection_;
};

// class Receiver
// {
// public:
//     Receiver(boost::asio::io_context& io_context, const std::string& host, const std::string& port)
//         : connection_(std::make_shared<ExchangeConnection<NSE, UDPProtocol>>(io_context, host, port))
//     {
//         connection_->start();
//     }

// private:
//     std::shared_ptr<ExchangeConnection<NSE, UDPProtocol>> connection_;
// };


class Receiver
{
public:
    Receiver(boost::asio::io_context& io_context, const std::string& host, const std::string& port)
        : io_context_(io_context), socket_(io_context)
    {
        // Resolve the host and port for UDP
        boost::asio::ip::udp::resolver resolver(io_context_);
        boost::asio::ip::udp::resolver::results_type endpoints = resolver.resolve(boost::asio::ip::udp::v4(), host, port);
        udp_endpoint_ = *endpoints.begin();

        // Open the UDP socket
        socket_.open(boost::asio::ip::udp::v4());

        // Bind the socket to the endpoint
        socket_.bind(udp_endpoint_);

        // Start listening for incoming messages
        doReceive();
    }

private:
    void doReceive()
    {
        socket_.async_receive_from(
            boost::asio::buffer(data_, max_length), udp_endpoint_,
            [this](const boost::system::error_code& ec, std::size_t length) {
                if (!ec)
                {
                    // Process the received data
                    std::cout.write(data_, length);
                    std::cout << std::endl;

                    // Continue listening for more messages
                    doReceive();
                }
                else
                {
                    std::cerr << "UDP Receive error: " << ec.message() << std::endl;
                }
            });
    }

    boost::asio::io_context& io_context_;
    boost::asio::ip::udp::socket socket_;
    boost::asio::ip::udp::endpoint udp_endpoint_;
    enum { max_length = 1024 };
    char data_[max_length];
};

int main(int argc, char* argv[])
{
    if (argc < 5) {
        std::cerr << "Usage: " << argv[0] << " <sender_host> <sender_port> <receiver_host> <receiver_port>" << std::endl;
        return 1;
    }

    boost::asio::io_context io_context;

    // Create and use the sender
    Sender udp_sender(io_context, argv[1], argv[2]);
    udp_sender.sendMessage("Hello from UDP sender!");

    // Create the receiver
    Receiver udp_receiver(io_context, argv[3], argv[4]);

    io_context.run();

    return 0;
}
