A hacker's guide to building, editing, and running OpenBR.

OpenBR needs a C++17 compiler, CMake 3.16 or later, Qt 6 and OpenCV 4.

---

# Linux

1. Install the compiler, CMake, Qt 6, OpenCV 4 and Eigen.

    Debian, Ubuntu and Kali:

        $ sudo apt-get update
        $ sudo apt-get install cmake build-essential qt6-base-dev libopencv-dev libeigen3-dev

    Fedora:

        $ sudo dnf install cmake gcc-c++ qt6-qtbase-devel opencv-devel eigen3-devel

    openSUSE:

        $ sudo zypper install cmake gcc-c++ qt6-base-devel opencv-devel eigen3-devel

2. Get the source.

        $ git clone https://github.com/rangertaha/openbr.git
        $ cd openbr

3. Build and install OpenBR.

        $ mkdir build # from the OpenBR root directory
        $ cd build
        $ cmake -DCMAKE_BUILD_TYPE=Release ..
        $ make -j$(nproc)
        $ sudo make install

4. (Optional) Hack OpenBR in Qt Creator.

        $ sudo apt-get install qtcreator
        $ qtcreator &

    From the "File" menu select "Open File or Project...", pick `openbr/CMakeLists.txt` and point it at your `build` directory. More information on Qt Creator is [here](https://doc.qt.io/qtcreator/).

5. (Optional) Test OpenBR.

        $ cd openbr/scripts
        $ ./downloadDatasets.sh
        $ cd ../build
        $ ctest

6. (Optional) Package OpenBR.

        $ cd openbr/build
        $ cpack -G TGZ

7. (Optional) Build the OpenBR documentation.

        $ cd openbr/docs
        $ pip install -r requirements.txt
        $ sh build_docs.sh
        $ mkdocs serve

    Then open `http://127.0.0.1:8000` in your browser.

---

# macOS

1. Install the Xcode Command Line Tools and [Homebrew](https://brew.sh/).

        $ xcode-select --install

2. Install CMake, Qt 6, OpenCV 4 and Eigen.

        $ brew install cmake qt opencv eigen

3. Get the source.

        $ git clone https://github.com/rangertaha/openbr.git
        $ cd openbr

4. Build and install OpenBR.

        $ mkdir build # from the OpenBR root directory
        $ cd build
        $ cmake -DCMAKE_PREFIX_PATH="$(brew --prefix qt);$(brew --prefix opencv)" -DCMAKE_BUILD_TYPE=Release ..
        $ make -j$(sysctl -n hw.ncpu)
        $ sudo make install

5. (Optional) Hack OpenBR in Qt Creator (`brew install --cask qt-creator`), then open `openbr/CMakeLists.txt` and point it at your `build` directory.

6. (Optional) Test, package and build the docs the same way as on Linux (steps 5 to 7).

---

# Windows

1. Install [Visual Studio 2022](https://visualstudio.microsoft.com/downloads/) (the free Community edition is fine) with the "Desktop development with C++" workload. It includes CMake.

2. Install Qt 6 for MSVC 2022 64-bit with the [Qt online installer](https://www.qt.io/download-qt-installer).

3. Download the OpenCV 4 Windows release from the [OpenCV releases page](https://github.com/opencv/opencv/releases) and extract it to `C:\opencv`.

4. Get the source. From "Git Bash":

        $ cd /c
        $ git clone https://github.com/rangertaha/openbr.git

5. Build OpenBR. From the "x64 Native Tools Command Prompt for VS 2022", adjusting the Qt version in the path to the one you installed:

        $ cd C:\openbr
        $ mkdir build
        $ cd build
        $ cmake -G "NMake Makefiles" -DCMAKE_PREFIX_PATH="C:/Qt/6.8.0/msvc2022_64;C:/opencv/build" -DCMAKE_INSTALL_PREFIX="./install" -DBR_INSTALL_DEPENDENCIES=ON -DCMAKE_BUILD_TYPE=Release ..
        $ nmake
        $ nmake install

    The result is in the `install` folder.

6. (Optional) Package OpenBR.

        $ cd C:\openbr\build
        $ cpack -G ZIP
