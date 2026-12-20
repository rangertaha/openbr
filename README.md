# OpenBR

OpenBR is a framework for face recognition and other biometrics, written in C++ with Qt 6 and OpenCV 4.

## Build

You need a C++17 compiler, CMake 3.16 or later, Qt 6 and OpenCV 4. On Debian, Ubuntu or Kali:

    $ sudo apt-get install cmake build-essential qt6-base-dev libopencv-dev libeigen3-dev
    $ git clone https://github.com/rangertaha/openbr.git
    $ cd openbr
    $ mkdir build && cd build
    $ cmake -DCMAKE_BUILD_TYPE=Release ..
    $ make -j$(nproc)
    $ sudo make install

On macOS, `brew install cmake qt opencv eigen` and pass `-DCMAKE_PREFIX_PATH="$(brew --prefix qt);$(brew --prefix opencv)"` to `cmake`.

See [docs/docs/install.md](docs/docs/install.md) for other distributions, macOS and Windows.
