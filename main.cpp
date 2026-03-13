#include "KernelMemory.h"
#include "Manager.h"
#include "ApplicationProcess.h"
#include <thread>
#include <mutex>

bool managerDone = false;

int main()
{
    KernelMemory kernelMemory;
    std::mutex registryMutex;

    Manager manager(&kernelMemory, &registryMutex);
    std::thread managerThread(&Manager::run, &manager);

    ApplicationProcess p1(1,128, &kernelMemory, &registryMutex);
    ApplicationProcess p2(2,256, &kernelMemory, &registryMutex);

    std::thread t1(&ApplicationProcess::run,&p1);
    std::thread t2(&ApplicationProcess::run,&p2);

    t1.join();
    t2.join();

    managerDone = true;
    managerThread.join();

    kernelMemory.printRegistry();
}