#ifndef __SERVER_H__
#define __SERVER_H__

#include <iostream>
#include <string>
#include <cstring>
#include <vector>
#include <unistd.h>
#include <sys/epoll.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <array>
#include <unordered_map>
#include <unordered_set>

#include "../common/objects.h"
#include "../exceptions/exceptions.h"

// Will work in one thread with nonblock sockets!

namespace epoll_settings {
    constexpr int MAX_EPOLL_EVENTS = 512;
}

class Server {
    int fd = -1;
    NetworkData data;
    struct sockaddr_in recv_addr;

    struct sockaddr_in make_sockaddr(void);

    std::string handler_messages(epoll_event& event);
    void broadcast_message(const std::unordered_set<int>& all_sessions, epoll_event& event, const std::string& msg);

public:
    Server(const NetworkData& net);
    ~Server();

    inline struct NetworkData get_network_data(void) const noexcept {
        return data;
    }

    inline int get_fd(void) const noexcept {
        return fd;
    }

    void init_socket(void);
    
    void start_listen(void);

    void run(void);
};


class EpollLoop {
    int epoll_fd = -1;
    int server_fd = -1;
    int count_fds;
    std::unordered_set<int> fds;

public:
    EpollLoop(int server_fd);
    ~EpollLoop();

    void add_fd(int fd);

    inline int get_epoll_fd(void) const noexcept { return epoll_fd; }
    
    inline std::unordered_set<int>& get_event_list(void) noexcept { return fds; }

    void remove_fd(struct epoll_event& event);
};

#endif // __SERVER_H__