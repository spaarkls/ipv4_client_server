#include <iostream>
#include <string>
#include <sys/epoll.h>

#include "src/helper.h"
#include "src/exceptions/exceptions.h"
#include "src/server/server.h"
#include "src/client/client.h"

void launch_client(struct CommandLineParams& params);
void launch_server(struct CommandLineParams& params);


int main(int argc, char *argv[]) {
    try {
        struct CommandLineParams params = parse_args(argc, argv);
        if (params.mode == Mode::Client) {
            launch_client(params);
            
        } else {
            launch_server(params);
        }
    
    } catch (ArgumentsException& e) {
        std::cerr << e.what() << std::endl;
        return 1;
        
    } catch (NetworkException& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}

void launch_client(struct CommandLineParams& params) {
    try {
        Client client(params.network_data, params.client_params);
        client.run();
        
    } catch (NetworkException& e) {
        std::cerr << e.what() << std::endl;
    }
}

void launch_server(struct CommandLineParams& params) {
    try {
        Server server(params.network_data);
        server.init_socket();
        server.start_listen();
        server.run();
    } catch (NetworkException& e) {
        std::cerr << e.what() << std::endl;
    }

}