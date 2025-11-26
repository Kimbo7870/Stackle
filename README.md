# Stackle

Hi!
If you're grading this: We seem to still have issues with building on different platforms, apparently it works fine for MacOS though.
If you want to build the project yourself, you can just run `./build.sh`, alternatively, we moved the `stackle` executable to the root of this project, which you can just execute.

## Prerequisites
Ensure you have the following installed:
- **Git**
- **CMake**
- **raylib** (this should be done automatically by CMake but just in case)

You can find instructions on installing raylib here: https://www.raylib.com/#supported-platforms

## Building Stackle
### On MacOS and Linxu
1. **Clone the repository**
```bash
git clone https://cisc320.caslab.queensu.ca/fall25_s3g3/stackle
cd stackle
```

2. **Make the script executable**
```bash
chmod +x ./build.sh
````

3. **Run the build script:**
```bash
./build.sh
```

### On Windows
The `build.bat` script will configure CMake, build the project, and run the executable.

1. **Clone the repository**
```bash
git clone https://cisc320.caslab.queensu.ca/fall25_s3g3/stackle
cd stackle
```

2. **Run the build script**
```bash
build.bat
```


