// samples.h - shared declarations for the vuesdk C++ samples.
#pragma once
#include "vuesdk/vuesdk.hpp"
#include <string>

void info(const std::string& path);                               // 1. open a file and read its summary
void solids(const std::string& path);                             // 2. read analytic geometry
void tree(const std::string& path);                               // 3. read the hierarchy and properties
void exportObj(const std::string& path, const std::string& out);  // 4. build meshes and write an OBJ file
void openAsync(const std::string& path);                          // 5. open on a worker thread
