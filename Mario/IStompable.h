#pragma once

class IStompable
{
public:
    virtual void OnStomp() = 0;
    virtual ~IStompable() = default;
};