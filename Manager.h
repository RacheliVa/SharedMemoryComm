#pragma once
#include "KernelMemory.h"
#include <mutex>

class Manager
{
private:
    KernelMemory* kernelMemory;
    int nextFreeOffset;
    std::mutex* registryMutex;

public:
    Manager(KernelMemory* km, std::mutex* m);
    void run();
};