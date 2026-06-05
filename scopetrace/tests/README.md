
# Scopetrace Tests

## Googletest Installation

### Windows

#### Clone
```
git clone --branch release-1.10.0 https://github.com/google/googletest.git
```

#### Build

Run cmd console as administrator

```
cd googletest
mkdir build
cd build
cmake -Dgtest_force_shared_crt=ON ../ -G "Visual Studio 16 2019"
cmake --build . --config Release
mkdir "C:\Program Files\googletest"
cmake --install . --config Release --prefix "C:\Program Files\googletest"
```
