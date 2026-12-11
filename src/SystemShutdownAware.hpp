#pragma once

class SystemShutdownAware
{
public:
    virtual ~SystemShutdownAware() = default;

    virtual bool isReadyForShutdown() const = 0;
    virtual void prepareForShutdown() = 0;
};