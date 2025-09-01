#include "server.h"

static std::string read_from_fd(int client_fd);
static void send_to_fd(int client_fd, const std::string& msg);

struct sockaddr_in Server::make_sockaddr(void) {
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(data.port);
    if (inet_pton(AF_INET, data.ip.c_str(), &addr.sin_addr) <= 0) {
        throw BadIp("Error: Incorrect ip in function inet_pton!");
    }
    return addr;
}

std::string Server::handler_messages(epoll_event& event) {
    std::string res = read_from_fd(event.data.fd);
    return res;
}

void Server::broadcast_message(const std::unordered_set<int>& all_sessions, epoll_event& event, const std::string& msg) {
    for (int client_fd : all_sessions) {
        std::cout << client_fd << std::endl;
    }
    
    for (int client_fd : all_sessions) {
        if (client_fd == event.data.fd) continue;
        if (client_fd == fd) continue;
        send_to_fd(client_fd, msg);
    }
}

Server::Server(const struct NetworkData& net) : data(net) {
    recv_addr = make_sockaddr();
}

Server::~Server() {
    if (fd >= 0) {
        close(fd);
    }
}

void Server::init_socket(void) {
    fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1) {
        throw BadInitSocket("Error: init fd socket!");
    }

    if (bind(fd, (const sockaddr*)&recv_addr, sizeof(recv_addr)) == -1) {
        throw BadInitSocket("Error: bind socket!");
    }

    int opt_val = 1;
    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt_val, sizeof(opt_val)) == -1) {
        throw BadInitSocket("Error: setsocket with SO_REUSEADDR!");
    }
    if (setsockopt(fd, SOL_SOCKET, SO_REUSEPORT, &opt_val, sizeof(opt_val)) == -1) {
        throw BadInitSocket("Error: setsocket with SO_REUSEPORT!");
    }
}

void Server::start_listen(void) {
    if (listen(fd, SOMAXCONN) == -1) {
        throw NetworkException("Error: listen!");
    }
}

void Server::run(void) {
    EpollLoop epol(fd);
    int epoll_fd = epol.get_epoll_fd();
    struct epoll_event ev_list[epoll_settings::MAX_EPOLL_EVENTS];
    std::cout << "Wait connections!\n";

    while (true) {
        struct epoll_event event; 

        int epoll_ret = epoll_wait(epoll_fd, ev_list, epoll_settings::MAX_EPOLL_EVENTS, -1);
        
        if (epoll_ret <= 0) {
            continue;
        }
 
        for (int i = 0; i < epoll_ret; i++) {
            if (ev_list[i].data.fd == fd) {
                int client_fd = accept(fd, nullptr, nullptr);
                epol.add_fd(client_fd);
                
            } else if (ev_list[i].events & (EPOLLERR | EPOLLHUP)) {
                epol.remove_fd(ev_list[i]);
            
            } else if (ev_list[i].events & EPOLLIN) {
                // std::cout << "EPOLLIN\n";
                std::unordered_set<int>& input_fds = epol.get_event_list();
                std::string message = handler_messages(ev_list[i]);
                if (message.empty()) {
                    // std::cout << "REMOVE\n";
                    epol.remove_fd(ev_list[i]);
                
                } else {
                    std::cout << message << std::endl;
                    // broadcast_message(input_fds, ev_list[i], message);
                }
            }
        }
    }
}


// Implement class EpollLoop!

EpollLoop::EpollLoop(int server_fd) : server_fd(server_fd), count_fds(0) {
    epoll_fd = epoll_create1(0);
    if (epoll_fd < 0 || server_fd < 0) {
        throw BadInitSocket("Error: init epoll_fd socket!");
    }
    add_fd(server_fd);
}

EpollLoop::~EpollLoop() {
    if (epoll_fd >= 0) {
        close(epoll_fd);
    }
}

void EpollLoop::add_fd(int client_fd) {
    if (client_fd < 0) {
        close(client_fd);
        throw BadEpollCtl("Error: at the add_fd(int fds) => fds < 0");
    }
    
    fcntl(client_fd, F_SETFL, (fcntl(client_fd, F_GETFL)) | O_NONBLOCK);
    struct epoll_event ev = {0};
    // ev.events = EPOLLIN | EPOLLET | EPOLLERR;
    ev.events = EPOLLIN | EPOLLERR;

    ev.data.fd = client_fd;
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_fd, &ev) == -1) {
        throw BadEpollCtl("Error: epoll_ctl ADD failed!");
    }
    fds.insert(client_fd);
}

void EpollLoop::remove_fd(struct epoll_event& event) {
    std::unordered_set<int>::iterator iter = fds.find(event.data.fd);
    if (iter == fds.end()) {
        throw NetworkException("Error: Bad client fd in event!\n");
    }
    int client_fd = *iter;
    if (epoll_ctl(epoll_fd, EPOLL_CTL_DEL, client_fd, NULL) == -1) {
        throw BadEpollCtl("Error: epoll_ctl DEL failed!");
    }
    
    fds.erase(client_fd);
    close(client_fd);
}

static std::string read_from_fd(int client_fd) {
    
    char buffer[1025];
    std::string msg;
    while (true) {
        int bytes = recv(client_fd, buffer, 1024, 0);
        if (bytes > 0) {
            msg.append(buffer, bytes);
        
        } else if (bytes == 0) {
            return {};
        
        } else {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                break;
            } else {
                perror("recv");
                return {};
            }
        }
    }
    return msg;
}

static void send_to_fd(int client_fd, const std::string& msg) {
    ssize_t total_sent = 0;
    ssize_t len = msg.size();

    while (total_sent < len) {
        ssize_t n_bytes = send(client_fd, msg.data() + total_sent, len - total_sent, 0);
        if (n_bytes > 0) {
            total_sent += n_bytes;
        } else if (n_bytes == -1) {
            break;
        
        } else {
            perror("send");
            break;
        }
    }
}