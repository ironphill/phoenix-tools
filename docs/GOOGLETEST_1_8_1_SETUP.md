# phoenix-mw

## GoogleTest 1.8.1 Installation

### Prerequisites

* Visual Studio 2019 with the **Desktop development with C++** workload installed
* CMake installed and available in `PATH`
* Git installed and available in `PATH`

### Get GoogleTest

```bat
git clone https://github.com/google/googletest.git
cd googletest
git checkout release-1.8.1

mkdir build
cd build
```

### Configure the Project

```bat
cmake .. -G "Visual Studio 16 2019" -A x64 ^
  -Dgtest_force_shared_crt=ON ^
  -DCMAKE_INSTALL_PREFIX=C:\projects\third_party\googletest\install
```

#### Explanation

**cmake ..**

Configure the project using the `CMakeLists.txt` file located in the parent directory (`..`).

**-G "Visual Studio 16 2019"**

Generate Visual Studio 2019 solution and project files.

**-A x64**

Build for the 64-bit Windows platform.

**-Dgtest_force_shared_crt=ON**

Force GoogleTest to use the shared Microsoft C Runtime (`/MD` or `/MDd`), ensuring compatibility with most Visual Studio projects.

**-DCMAKE_INSTALL_PREFIX=C:\projects\third_party\googletest\install**

Specify the installation directory where GoogleTest headers and libraries will be copied when the INSTALL target is executed.

### Build and Install

```bat
cmake --build . --config Release --target INSTALL
```

This command builds GoogleTest in Release mode and installs the generated headers and libraries into:

```text
C:\projects\third_party\googletest\install
```

### Install to Shared Location

Create the directory:

```text
C:\Program Files\googletest
```

Copy the following folders from:

```text
C:\projects\third_party\googletest\install
```

to:

```text
C:\Program Files\googletest
```

Folders to copy:

```text
include
lib
```

The resulting structure should be:

```text
C:\Program Files\googletest
├── include
└── lib
```

> Administrator privileges may be required when copying files into `C:\Program Files`.

### Verify Installation

Verify that the following directories exist:

```text
C:\Program Files\googletest\include
C:\Program Files\googletest\lib
```

The `include` directory should contain GoogleTest header files and the `lib` directory should contain the generated GoogleTest and GoogleMock libraries.

### Notes

* Run all commands from a **Developer Command Prompt for Visual Studio 2019**.
* The `INSTALL` target automatically builds any targets that are not already up to date before installing them.
* The GoogleTest repository also contains GoogleMock, which will be built and installed together with GoogleTest.
* If your project requires Debug libraries, build them separately:

```bat
cmake --build . --config Debug --target INSTALL
```
