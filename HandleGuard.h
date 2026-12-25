#pragma once
#include <windows.h>

class HandleGuard
{
    private:
    HANDLE handle_ = nullptr;

    public:
    explicit HandleGuard(HANDLE h) noexcept: handle_(h)
    {

    }
    ~HandleGuard()
    {
        if(is_valid())
        {
            CloseHandle(handle_);
        }
    }
    
    HandleGuard(const HandleGuard&) = delete;
    HandleGuard& operator= (const HandleGuard&) = delete;

    HandleGuard(HandleGuard&& other) noexcept
    {
        this->handle_ = other.handle_;
        other.handle_ = nullptr;
    }

    HandleGuard& operator = (HandleGuard&& other) noexcept
    {
        if(this != &other)
        {
            if(is_valid())
            {
                CloseHandle(this->handle_);
            }
            
            this->handle_ = other.handle_;
            other.handle_ = nullptr;
            
        }
        return *this;
    }

    bool is_valid() const noexcept
    {
        return handle_ != nullptr && handle_ != INVALID_HANDLE_VALUE;
    }

    HANDLE get() const noexcept
    {
        return handle_;
    }
};
