#pragma once

class Tickable
{
public:
    bool virtual tick(float delta) = 0;
    virtual ~Tickable() = 0;
};

inline Tickable::~Tickable() {};
