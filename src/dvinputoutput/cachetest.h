#ifndef DVIEWCACHETEST_H
#define DVIEWCACHETEST_H

#include "diagnosistest.h"
#include "diagnosistestresult.h"
#include "diagnosistestfactoryregister.h"

namespace dview {

class CacheTest : public DiagnosisTest {
Q_OBJECT
public:
    CacheTest(QObject *parent = 0);
    ~CacheTest();

    DiagnosisTestResult run();

    
    QString getDescription() const override;

protected:
    virtual unsigned int getFreeSpace(const QString &cachePath);
    virtual unsigned int getMinimumFreeSpace();
    virtual bool doesCacheDirectoryHaveReadWritePermissions(const QString &cachePath);
    virtual bool isCacheOnDefaultPath();
};

static DiagnosisTestFactoryRegister<CacheTest> registerCacheTest("CacheTest");

} 

#endif
