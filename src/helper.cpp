#include "helper.h"

static void process_addr(struct CommandLineParams& params, const std::string& addr);

static void process_mode(struct CommandLineParams& params, const std::string& mode);

static void process_connections(struct CommandLineParams& params, const std::string& connections);

static void process_seed(struct CommandLineParams& params, const std::string& seed);


struct CommandLineParams parse_args(int argc, char *argv[]) {
    if (argc < args_config::MIN_ARGS || argc > args_config::MAX_ARGS) {
        throw BadCountArguments("Error run! Template usage: ./gen-app --addr <ip:port> --mode <client|server> [if MODE==client: --connections <int> --seed <int>]");
    }
    
    struct CommandLineParams params;
    
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == args_keys::ADDR && i + 1 < argc) {
            process_addr(params, argv[++i]);    
        
        } else if (arg == args_keys::MODE && i + 1 < argc) {
            process_mode(params, argv[++i]);
        
        } else if (arg == args_keys::CONNECTIONS && i + 1 < argc) {
            process_connections(params, argv[++i]);

        } else if (arg == args_keys::SEED && i + 1 < argc) {
            process_seed(params, argv[++i]);

        } else {
            throw UnknownArgument(("Error: unknown arg: " + arg + " or have no parameters for " + arg).c_str());
        }
    }

    if (params.mode == Mode::Client && (params.client_params.connection_count == -1 || params.client_params.seed == -1)) {
        throw BadCountArguments("Error: For client neccessary forward args: --addr <ip:port> --mode <Clinet> --connections <int> --seed <int>");
    } 
    if (params.mode == Mode::Server && (params.client_params.connection_count != -1 || params.client_params.seed != -1)) {
        throw BadCountArguments("Error: so much args for server mode!");
    }

    return params;
}

static void process_addr(struct CommandLineParams& params, const std::string& addr) {
    size_t delim_pos = addr.find(':');
    if (delim_pos == std::string::npos) {
        throw UnknownArgument("Error: incorrect --addr format. Use --addr <ip:port>");
    }
    std::string ip = addr.substr(0, delim_pos);

    if (ip == args_values::LOCALHOST) {
        params.network_data.ip = "127.0.0.1";
    } else if (ip_is_valid(ip)) {
        params.network_data.ip = ip;
    } else {
        throw BadIp(("Error: incorrect ip format: " + ip).c_str());
    }

    std::string port = addr.substr(delim_pos + 1);
    if (only_digits(port)) {
        params.network_data.port = atoi(port.c_str());
        if (params.network_data.port > 65535) {
            throw BadPort("Error: port must be between 0 and 65535");
        }

    } else {
        throw BadPort("Error: port must be integer!");
    }
}

static void process_mode(struct CommandLineParams& params, const std::string& mode) {
    std::string lower_string = to_lower(mode);
    
    if (lower_string == args_values::CLIENT) {
        params.mode = Mode::Client;
    
    } else if (lower_string == args_values::SERVER) {
        params.mode = Mode::Server;
    
    } else {
        throw UnknownArgument(("Error: unknown arg: " + mode).c_str());
    }
}

static void process_connections(struct CommandLineParams& params, const std::string& connections) {
    if (only_digits(connections)) {
        params.client_params.connection_count = atoi(connections.c_str());
    
    } else {
        throw BadTypeArgument("Error: key --connections must be integer! --connections <int>");
    }

}

static void process_seed(struct CommandLineParams& params, const std::string& seed) {
    if (only_digits(seed)) {
        params.client_params.seed = atoi(seed.c_str());
    
    } else {
        throw BadTypeArgument("Error: key --seed must be integer! --seed <int>");
    }
}

std::string to_lower(const std::string& str) {
    std::string res;
    res.reserve(str.size());

    for (int i = 0; i < str.size(); i++) {
        res.push_back(static_cast<char>(tolower(static_cast<unsigned char>(str[i]))));
    }

    return res;
}

bool only_digits(const std::string& str_digit) noexcept {
    bool is_digit = true;
    for (int i = 0; i < str_digit.size() && is_digit; i++) {
        if (!isdigit(str_digit[i])) {
            is_digit = false;
        }
    }
    return is_digit;
}

bool ip_is_valid(const std::string& ip) {
    int digit = 0;
    int count_dots = 0;
    std::string str_digit;
    bool is_valid = true;

    for (int i = 0; i < ip.size() && is_valid; i++) {
        if (isdigit(ip[i])) {
            str_digit += ip[i];
        
        } else if (ip[i] == '.') {
            count_dots++;
            digit = atoi(str_digit.c_str());
            if (digit > 255) {
                is_valid = false;
            }
            str_digit.clear();
        
        } else {
            is_valid = false;
        }
    }
    if (!str_digit.empty()) {
        digit = atoi(str_digit.c_str());
        if (digit > 255 || count_dots != 3) {
            is_valid = false;
        }
    } else {
        is_valid = false;
    }
    return is_valid;
}
