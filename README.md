# Project
This is a solution to the [Electric Charger Challenge](https://gitlab.com/electric-era-public/coding-challenge-charger-uptime). This project solution is do in C++ using CMake and Ninja as the build system and compiled with either GCC, Clang, and MSVC.

<br>

# Setup
Install the below tools and versions or later and make sure they are accessable from your terminal of your choice.
*  CMake 4.3.0
*  Ninja 1.13.1
*  Compiler
   *  GCC 11.4.0
   *  Clang 21.1.0

<br>

# Running

**These are the preset build configurations that you can run:**
* GCC-Debug
* Clang-Debug
* MSVC-Debug
* GCC-Release
* Clang-Release
* MSVC-Release

<br>

---
<br>

>**NOTE:**  
If you are running on Windows you will need to run the *windows_setup.ps1* script to make **MSVC-\*** configurations work.
Also you will have to run in a Linux-like terminal for the **Clang-\*** or **GCC-\*** presets.


**Then you can run the following commands to compile the library with one of these presets:**
1. cmake --preset **\<PRESET>** -DBUILD_LIB=true -DBUILD_TEST=false
2. cmake --build --preset **\<PRESET>** --target install

<br>

---
<br>

**Then you can build the application:**
1. cmake --preset **\<PRESET>** -DBUILD_LIB=false -DBUILD_TEST=false
1. cmake --build --preset **\<PRESET>**

**Then you can run the application from:**

*./Cmake/Install/**\<PRESET>**/bin*

<br>

---
<br>

***To run the test you will need to do the following:***

**Build the library for testing:**
1. cmake --preset **\<PRESET>** -DBUILD_TEST=true -DBUILD_LIB=true
1. cmake --build --preset **\<PRESET>** --target install

<br>

---
<br>

**Build and run the test:**
1. cmake --preset **\<PRESET>** -DBUILD_TEST=true -DBUILD_LIB=false
1. cmake --build --preset **\<PRESET>**

<br>

---
<br>

>**NOTE:**  
For testing you might have to move around the application and libraries for it to run correctly.

<br>

>**NOTE:**  
Along with the required messaging to the standard out, the application will also write error message to the error out stream.

<br>

# Decision

There are a few things in this application that are not fully formed systems that would need to be updated for a released product.

## Error Handling and Logging
Currently the application does not use a logging system for issues or problems. This should be updated in a production enviroment to make sure we are not lossing information.  Secondly the error handling and response is very simplistic.  When the application hits an error it exits with a generic message about where the error happened but with little other details.

## Unique Station Id's and Charger Id's Check
Part of the definition of the project was that Station Id's are unique in the file.  Currently the application inforces this requirement.  How this check is done is not as performant as it should be and probably will cause an issue when the station count gets high.
The problem with checking the Station Id's also goes for the Charger Id's.  

## Parsing and File Format
I would have prefered to have a count for both the number of stations and the number of charger logs. This would have made the parsing a bit cleaner. Also having a count for the number of chargers at a station would make the tokenization code cleaner.
