#pragma once

struct ISubscribe {
    virtual ~ISubscribe() = default;
    virtual void Delete() = 0;
    inline bool IsDeprecated() const { return isDeprecated; }
protected:
    bool isDeprecated{ false };
};