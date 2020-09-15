#ifndef _LOGGING_
#define _LOGGING_

#include <QString>

const unsigned long CIF_UseFloatingInternalRepresentation = 0x0002000;





namespace dview {
    void beginLogging();
     
                                                             
                            
      
    QString getLogFilePath();
     
                                 
       
                                                                           
                                       
       
                                                          
      
    QString getLogConfFilePath();
    

    void debugLog(const QString &msg, const QString &file, int line, const QString &function);
    void infoLog(const QString &msg, const QString &file, int line, const QString &function);
    void warnLog(const QString &msg, const QString &file, int line, const QString &function);
    void errorLog(const QString &msg, const QString &file, int line, const QString &function);
    void fatalLog(const QString &msg, const QString &file, int line, const QString &function);
    void verboseLog(int vLevel, const QString &msg, const QString &file, int line, const QString &function);
    void traceLog(const QString &msg, const QString &file, int line, const QString &function);
}


#if _MSC_VER  
    #define LOG_FUNC __FUNCSIG__
#elif __GNUC__  
    #define LOG_FUNC __PRETTY_FUNCTION__
#elif defined(__clang__) && (__clang__ == 1)  
    #define LOG_FUNC __PRETTY_FUNCTION__
#elif __INTEL_COMPILER  
    #define LOG_FUNC __PRETTY_FUNCTION__
#else
    #if defined(__func__)
        #define LOG_FUNC __func__
    #else
        #define LOG_FUNC ""
    #endif
#endif




#ifdef QT_NO_DEBUG
    #define DEBUG_LOG(msg) while (false)
#else
    #define DEBUG_LOG(msg) dview::debugLog(msg,__FILE__,__LINE__,LOG_FUNC)
#endif

#define INFO_LOG(msg) dview::infoLog(msg,__FILE__,__LINE__,LOG_FUNC)
#define WARN_LOG(msg) dview::warnLog(msg,__FILE__,__LINE__,LOG_FUNC)
#define ERROR_LOG(msg) dview::errorLog(msg,__FILE__,__LINE__,LOG_FUNC)
#define FATAL_LOG(msg) dview::fatalLog(msg,__FILE__,__LINE__,LOG_FUNC)
#define VERBOSE_LOG(vLevel, msg) dview::verboseLog(vLevel, msg,__FILE__,__LINE__,LOG_FUNC)
#define TRACE_LOG(msg) dview::traceLog(msg,__FILE__,__LINE__,LOG_FUNC)




#endif 
