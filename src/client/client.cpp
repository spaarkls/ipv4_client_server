#include "client.h"


// Can move this function to common or helper;
struct sockaddr_in Client::make_sockaddr() {
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(data.port);
    if (inet_pton(AF_INET, data.ip.c_str(), &addr.sin_addr) == -1) {
        throw BadIp("Error: Incorrect ip in function inet_pton!");
    }
    return addr;
}

void Client::connect_to_server() {
    fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        throw NetworkException("Error: create client socket");
    }

    if (connect(fd, (const sockaddr*)&send_addr, sizeof(send_addr)) == -1) {
        throw NetworkException("Error: connection to server!");
    }
}

void Client::receive_data() {
    std::string buffer;
    while (true) {
        buffer.clear();
        buffer.resize(1024);
        ssize_t bytes = recv(fd, buffer.data(), buffer.size(), 0);
        if (bytes == 0) {
            continue;
        }
        std::cout << "RECEIVED: ";
        std::cout.write(buffer.data(), bytes) << std::endl; 
    }
}

void Client::send_data(int client_fd, std::thread::id id_thread) {
    // create random_digit for many threads
    std::mt19937 gen(client_data.seed + std::hash<std::thread::id>{}(id_thread));
    std::uniform_int_distribution<int> char_range(0, 25);
    std::uniform_int_distribution<int> size_range(1, 1024);
    int message_size = size_range(gen);

    std::string message(message_size, 0);

    for (int i = 0; i < message_size; i++) {
        message[i] = 'A' + char_range(gen);
    } 

    send(client_fd, message.data(), message.size(), 0);
}


Client::Client(const struct NetworkData& data, const struct ClientParams& params)
    : data(data), client_data(params) { 
    send_addr = make_sockaddr();
}

Client::~Client() {
    if (fd >= 0) {
        close(fd);
    }
}

void Client::run(void) {
    std::vector<std::thread> threads;
    for (int i = 0; i < client_data.connection_count; i++) {
        threads.emplace_back([this]{
            while (true) {
                int local_fd = socket(AF_INET, SOCK_STREAM, 0);
                if (connect(local_fd, reinterpret_cast<const sockaddr *>(&send_addr), sizeof(send_addr)) < 0) {
                    close(local_fd);
                    continue;
                }
                send_data(local_fd, std::this_thread::get_id());
                close(local_fd);
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }
}

