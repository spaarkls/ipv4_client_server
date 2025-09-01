#ifndef __OBJECTS_H__
#define __OBJECTS_H__
#include <iostream>
#include <string>

enum class Mode { Client, Server };

struct NetworkData {
    std::string ip; 
    int port;

    NetworkData() : ip(""), port(-1) {}
};

struct ClientParams {
    int connection_count;
    int seed;

    ClientParams() : connection_count(-1), seed(-1) {}
};

#endif // __OBJECTS_H__