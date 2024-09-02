from setuptools import setup, Extension
from Cython.Build import cythonize
import numpy as np

ext_modules = [
    Extension(
        "momentum_strategy",
        sources=["momentum_strategy.pyx"],
        language="c++",
        include_dirs=[np.get_include()]
    )
]

setup(
    name="MomentumStrategy",
    ext_modules=cythonize(ext_modules),
)
