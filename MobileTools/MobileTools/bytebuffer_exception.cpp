#include "stdafx.h"
#include "bytebuffer_exception.h"

GeetPutula::ByteBufferException::ByteBufferException(const char *message) 
    :_message(message)
{
}

const char* GeetPutula::ByteBufferException::what() const throw()
{
    return _message;
}

