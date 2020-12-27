#include "windowsportinusebyanotherapplication.h"
#include "logging.h"


#include <windows.h>

#include <iphlpapi.h>

#include <comdef.h>

#include <process.h>

namespace dview {

WindowsPortInUseByAnotherApplication::WindowsPortInUseByAnotherApplication()
{
}

WindowsPortInUseByAnotherApplication::~WindowsPortInUseByAnotherApplication()
{
}

bool WindowsPortInUseByAnotherApplication::isPortInUseByAnotherApplication(int port, bool &error)
{
    int DicomViewerPId = _getpid();
    bool inUseByAnotherApplication = false;
    error = false;

    PMIB_TCPTABLE_OWNER_MODULE tcpTable = getTCPTables();    
    if (!tcpTable)
    {
        error = true;
        return false;
    }
    DWORD numberOfEntries = tcpTable->dwNumEntries;
    DWORD index = 0;
    bool found = false;

    while (!found && index < numberOfEntries)
    {
        MIB_TCPROW_OWNER_MODULE module = tcpTable->table[index++];
        int pId = module.dwOwningPid;
        int localPort = htons((short)module.dwLocalPort);
        
        if (localPort == port)
        {
            found = true;
            if (pId == DicomViewerPId)
            {
                inUseByAnotherApplication = false;
            }
            else
            {
                inUseByAnotherApplication = true;
            }
        }
    }

    free(tcpTable);
    return inUseByAnotherApplication;
}

PMIB_TCPTABLE_OWNER_MODULE WindowsPortInUseByAnotherApplication::getTCPTables()
{
    PVOID tcpTable = NULL;
    DWORD size = 0;
    DWORD result = 0;
    
    
    
    
    bool found = false;
    while (!found)
    {
        
        GetExtendedTcpTable(NULL, &size, true, AF_INET, TCP_TABLE_OWNER_MODULE_ALL, 0);
        
        tcpTable = malloc(size);
        
        result = GetExtendedTcpTable(tcpTable, &size, true, AF_INET, TCP_TABLE_OWNER_MODULE_ALL, 0);
        
        if (result == ERROR_INSUFFICIENT_BUFFER)
        {
            free(tcpTable);
        }
        else if (result == NO_ERROR)
        {
            
            found = true;
        }
        else
        {
            
            found = true;
            ERROR_LOG(QString("Error al obtenir la taula TCP: %1").arg(GetLastError()));
            free(tcpTable);
            tcpTable = NULL;
        }
    }

    return (PMIB_TCPTABLE_OWNER_MODULE)tcpTable;
}

} 
