#include <windows.h>
#include <tlhelp32.h>
#include "HandleGuard.h"
#include <iostream>
#include <unordered_map>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <utility>

std::wstring currentTimeStamp()
{
    SYSTEMTIME st{};
    GetLocalTime(&st);

    std::wostringstream oss;
    oss << std::setfill(L'0')
        << st.wYear << L"-"
        << std::setw(2) << st.wMonth << L"-"
        << std::setw(2) << st.wDay << L" "
        << std::setw(2) << st.wHour << L":"
        << std::setw(2) << st.wMinute << L":"
        << std::setw(2) << st.wSecond;
    return oss.str();
}

struct ProcessInfo
{
    std::wstring name;
    DWORD ppid;
};

std::unordered_map<DWORD, ProcessInfo> snapshotprocesses()
    {
        HANDLE handle = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if(handle == INVALID_HANDLE_VALUE)
        {
            std::wcerr << GetLastError() << std::endl;
            return {};
        }

        HandleGuard snapshot(handle);
        PROCESSENTRY32W pe{};
        pe.dwSize = sizeof(pe);

        std::unordered_map<DWORD, ProcessInfo> result;
        if(!Process32FirstW(snapshot.get(), &pe))
        {
            std::wcerr << GetLastError() << std::endl;
            return {};
        }
        do
        {
            result[pe.th32ProcessID] = ProcessInfo
            {
                pe.szExeFile,
                pe.th32ParentProcessID
            };
        }
        while(Process32NextW(snapshot.get(), &pe));
        return result;
    }


int main()
{

    auto prev = snapshotprocesses();
    std::wofstream logFile(L"win_sec_monitor.log", std::ios::app);
    if(!logFile)
    {
        std::wcerr << L"failed to open log file" << std::endl;
        return 1;
    }
    while(true)
    {
        Sleep(2000);
        auto curr = snapshotprocesses();
        for(const auto& [pid, info] : curr)
        {
            if(!prev.contains(pid))
            {
                std::wstring line = L"[" + currentTimeStamp() + L"] [+] "
                + std::to_wstring(pid) + L" (PPID: " + std::to_wstring(info.ppid) + L"): "
                + info.name;
                std::wcout << line << std::endl;
                logFile << line << std::endl;
            }
        }
        for(const auto& [pid,info] : prev)
        {
            if(!curr.contains(pid))
            {
                std::wstring line = L"[" + currentTimeStamp() + L"] [-] "
                + std::to_wstring(pid) + L" (PPID: " + std::to_wstring(info.ppid) + L"): "
                + info.name;
                std::wcout << line << std::endl;
                logFile << line << std::endl;
            }
        }
        prev =  std::move(curr);
    }

    return 0;
    
}