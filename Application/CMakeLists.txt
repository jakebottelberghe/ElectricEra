if(UNIX)
    # --- Linux-only RPATH logic ---
    set(CMAKE_SKIP_BUILD_RPATH FALSE)
    set(CMAKE_BUILD_WITH_INSTALL_RPATH FALSE)
    
    # This tells the EXE to look in its own directory for the .so
    set(CMAKE_INSTALL_RPATH "$ORIGIN") 
    
    # Or look in a specific 'lib' folder relative to the EXE
    set(CMAKE_INSTALL_RPATH "$ORIGIN/../lib")
    
    message(STATUS "Configuring RPATH for Linux build")
endif()

add_executable(application Main.cpp)
target_compile_features(application PUBLIC cxx_std_20)

find_package(charger_lib REQUIRED)
target_link_libraries(application PRIVATE charger_lib::charger_lib)

install(TARGETS application RUNTIME DESTINATION bin)