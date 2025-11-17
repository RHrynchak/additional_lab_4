#pragma once

struct Operation{
    enum Type{
        READ,
        WRITE,
        STRING
    };
    Type type;
    int index;
    int value;
};