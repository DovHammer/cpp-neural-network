#include "Data.hpp"


uint32_t ReadInt(std::ifstream& f){
    unsigned char b[4];
    if(!f.read(reinterpret_cast<char*>(b),4)) throw std::runtime_error("bad header");
    return (uint32_t(b[0]) << 24) | (uint32_t(b[1]) << 16) | (uint32_t(b[2]) << 8) | (uint32_t(b[3]));   
}


Data LoadImages(const std::string& path){
    std::ifstream f(path, std::ios::binary);
    if (!f or  ReadInt(f) != 2051) throw std::runtime_error("bad image file: " + path);
    uint32_t n = ReadInt(f), rows = ReadInt(f), cols = ReadInt(f);
    Data images(n,std::vector<double>(rows*cols));
    std::vector<unsigned char> buf(rows*cols);
    for(auto& img : images){
        if (!f.read(reinterpret_cast<char*>(buf.data()),buf.size())) throw std::runtime_error("file too short" + path);
        for (size_t i = 0; i < buf.size(); ++i){
            img[i] = buf[i]/255.0; //converts pixels to 0-1
        }
    }
    return images;
}

Data LoadLabels(const std::string& path){
    std::ifstream f(path,std::ios::binary);
    if (!f or ReadInt(f) != 2049) throw std::runtime_error("bad lavel file" + path);
    uint32_t n = ReadInt(f);

    Data labels(n, std::vector<double>(10,0.0));
    for (auto& oneHot : labels){
        int d = f.get();
        if (d < 0 or d>9) throw std::runtime_error("bad label in " + path);
        oneHot[d] = 1.0;
    }
    return labels;
}
