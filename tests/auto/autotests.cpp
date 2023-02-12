#include "autotest.h"

#include <iostream>

#include "logging.h"
#include "easylogging++.h"
INITIALIZE_EASYLOGGINGPP

#include <QDir>







namespace AutoTest
{
inline TestList selectTestsToExecute(const QStringList& options)
{
    if (options.isEmpty())
    {
        return testList();
    }

    TestList selectedTests;
    foreach (QObject *test, testList())
    {
        bool found = false;
        QStringListIterator iterator(options);
        while (!found && iterator.hasNext())
        {
            if (test->objectName().contains(iterator.next(), Qt::CaseInsensitive))
            {
                found = true;
                selectedTests << test;
            }
        }
    }
    return selectedTests;
}

inline int run()
{
    int ret = 0;
    QString dirToSaveTests;
    QStringList testsToExecuteOptions;

    
    QStringList arguments = qApp->arguments();
    if (arguments.contains("-saveOutputToDir"))
    {
        int argumentPosition = arguments.indexOf("-saveOutputToDir");
        arguments.removeAt(argumentPosition);
        dirToSaveTests = arguments.value(argumentPosition);
        if (dirToSaveTests.isEmpty() || dirToSaveTests.startsWith("-"))
        {
            std::cerr << "ERROR: Argument -saveOutputToDir needs a directory path as option" << std::endl;
            return -1;
        }
        else
        {
            arguments.removeAt(argumentPosition);
        }

        QDir dir(dirToSaveTests);
        if (dir.exists()) 
        {
            if (!dir.entryList(QDir::AllEntries | QDir::NoDotAndDotDot).isEmpty())
            {
                std::cerr << "ERROR: The directory to save the ouput files has to be empty." << std::endl;
                return -1;
            }
        }
        else
        {
            if (!dir.mkpath(dir.absolutePath()))
            {
                std::cerr << qPrintable(QString("ERROR: Unable to create dir: %1").arg(dir.absolutePath())) << std::endl;
                return -1;
            }
        }
    }
    else if (arguments.contains("-testsToExecute"))
    {
        int argumentPosition = arguments.indexOf("-testsToExecute");
        arguments.removeAt(argumentPosition);
        while (argumentPosition < arguments.size() && !arguments.at(argumentPosition).startsWith("-"))
        {
            testsToExecuteOptions << arguments.at(argumentPosition);
            arguments.removeAt(argumentPosition);
        }

        if (testsToExecuteOptions.isEmpty())
        {
            std::cerr << "ERROR: Argument -testsToExecute needs a list of tests to execute" << std::endl;
            return -1;
        }

    }

    
    int modifiedArgc = arguments.count();
    char **modifiedArgv = new char*[modifiedArgc];
    int i = 0;
    foreach (const QString &argument, arguments)
    {
        
        char *tempArgument = new char[argument.length() + 1];
        qstrcpy(tempArgument, argument.toStdString().c_str());
        modifiedArgv[i] = tempArgument;
        i++;
    }

    foreach (QObject *test, selectTestsToExecute(testsToExecuteOptions))
    {
#ifdef Q_OS_WIN
        FILE *stream;
        bool closeStream = false;

        if (!dirToSaveTests.isEmpty())
        {
            errno_t error = freopen_s(&stream, qPrintable(QString("%1/%2.txt").arg(dirToSaveTests).arg(test->objectName())), "w", stdout);
            closeStream = error == 0;
        }

        ret += QTest::qExec(test, modifiedArgc, modifiedArgv);
        
        if (closeStream)
        {
            fclose(stream);
        }
#else
        if (!dirToSaveTests.isEmpty())
        {
            freopen(qPrintable(QString("%1/%2.txt").arg(dirToSaveTests).arg(test->objectName())), "w", stdout);
        }
        ret += QTest::qExec(test, modifiedArgc, modifiedArgv);
#endif
    }

    
    for (int i = 0; i < modifiedArgc; i++)
    {
        delete[] modifiedArgv[i];
    }

    delete[] modifiedArgv;
    return ret;
}
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    dview::beginLogging();
    return AutoTest::run();
}
