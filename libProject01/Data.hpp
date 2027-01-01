#pragma once

#include <cstdint>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>

/* An image file looks like the following
 * Header - four 4 byte integers [2051][60000][row][col] for image
 * image - 784 bytes
 * image - 784 bytes etc
*/


using Data = std::vector<std::vector<double>>;

uint32_t ReadInt(std::ifstream& f);
Data LoadImages(const std::string& path);
Data LoadLabels(const std::string& path);