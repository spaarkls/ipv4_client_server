#ifndef __EXCEPTIONS_H__
#define __EXCEPTIONS_H__
#include <iostream>


/**
 * NETWORK EXCEPTION
 */

class NetworkException : public std::exception {
    std::string error_msg;

public:
    NetworkException(const char *msg) : error_msg(msg)
        { }

    virtual const char *what(void) const noexcept override;
};


class BadIp : public NetworkException {
public:
    BadIp(const char *msg) : NetworkException(msg)
        { } 
};


class BadPort : public NetworkException {
public:
    BadPort(const char *msg) : NetworkException(msg)
        { }    
};

class BadInitSocket : public NetworkException {
public:
    BadInitSocket(const char *msg) : NetworkException(msg)
        { }
};

class BadEpollCtl : public NetworkException {
public:
    BadEpollCtl(const char *msg) : NetworkException(msg)
        { }
};


/** ----------------------
 * ARGUMENTS EXCEPTION
 *  ----------------------
*/ 

class ArgumentsException : std::exception {
    std::string error_msg;    
    
public:
    ArgumentsException(const char *msg) : error_msg(msg)
        { }

    virtual const char *what(void) const noexcept override;
};


class BadCountArguments : public ArgumentsException {
public:
    BadCountArguments(const char *msg) : ArgumentsException(msg)
        { }
};


class BadTypeArgument : public ArgumentsException {
public:
    BadTypeArgument(const char *msg) : ArgumentsException(msg)
        { }
};


class UnknownArgument : public ArgumentsException {
public:
    UnknownArgument(const char *msg) : ArgumentsException(msg)
        { }
};

#endif // __EXCEPTIONS_H__