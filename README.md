# phoenix-mw

## GoogleTest 1.8.1 Installation


### Get Google Tests

```
git clone https://github.com/google/googletest.git
cd googletest
git checkout release-1.8.1
cmake .. -G "Visual Studio 16 2019" -A x64 ^  -Dgtest_force_shared_crt=ON ^  -DCMAKE_INSTALL_PREFIX=C:\projects\third_party\googletest\install
```
### Configure the project

#### Explanation:

cmake ..
Configure the project using the CMakeLists.txt file located in the parent directory (..).

-G "Visual Studio 16 2019"
Generate a Visual Studio 2019 solution and project files.

-A x64
Build for the 64-bit Windows platform.

-Dgtest_force_shared_crt=ON
Force GoogleTest to use the shared Microsoft C Runtime (/MD or /MDd), ensuring compatibility with most Visual Studio projects.

-DCMAKE_INSTALL_PREFIX=C:\projects\third_party\googletest\install
Specify the installation directory where GoogleTest headers and libraries will be copied when the INSTALL target is executed.


#### Build 

```
cmake --build . --config Release --target INSTALL
```

#### Install
Create folder C:\Program Files\googletest\install and copy folders from 1googletest\install there. The folders are:
- /include 
- /lib