#ifndef __CLIENT_H__
#define __CLIENT_H__
#include <iostream>

#include <sys/socket.h>
#include <arpa/inet.h>
#include <vector>
#include <mutex>
#include <unistd.h>
#include <cstring>
#include <thread>
#include <random>

#include "../exceptions/exceptions.h"
#include "../common/objects.h"

class Client {
    NetworkData data;
    ClientParams client_data;
    
    int fd = -1;
    struct sockaddr_in send_addr;
    
    struct sockaddr_in make_sockaddr(void);
    void connect_to_server(void);
    void send_data(int client_fd, std::thread::id num_of_thread);
    void receive_data(void);


public:
    Client(const struct NetworkData& data, const struct ClientParams& params);
    ~Client();

    void run(void);
};

#endif // __CLIENT_H__