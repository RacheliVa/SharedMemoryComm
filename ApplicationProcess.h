#pragma once
#include "KernelMemory.h"
#include <mutex>

class ApplicationProcess
{
private:
    int processId;
    int requestedBufferSize;
    KernelMemory* kernelMemory;
    std::mutex* registryMutex;

public:
    ApplicationProcess(int pid, int size, KernelMemory* km, std::mutex* m);
    void run();
};