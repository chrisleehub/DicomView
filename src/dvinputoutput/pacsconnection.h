#ifndef PACSCONNECTION
#define PACSCONNECTION

#include "pacsdevice.h"

struct T_ASC_Network;
struct T_ASC_Parameters;
struct T_ASC_Association;
class OFCondition;
class QString;

namespace dview {

 
                                                                                                                                
   
class PACSConnection {

public:
    enum PACSServiceToRequest { Query, RetrieveDICOMFiles, Echo, SendDICOMFiles };

    
    
    PACSConnection(PacsDevice pacsDevice);
    virtual ~PACSConnection();

    
    
    
    virtual bool connectToPACS(PACSServiceToRequest pacsServiceToRequest);

    
    
    PacsDevice getPacs();

    
    
    T_ASC_Association* getConnection();

    
    
    T_ASC_Network* getNetwork();

    
    void disconnect();

private:
    
    
    
    OFCondition configureEcho();

    
    
    OFCondition configureFind();

    
    
    
    OFCondition configureMove();

    
    
    OFCondition configureStore();

    
    
    
    QString constructPacsServerAddress(PACSServiceToRequest pacsServiceToRequest, PacsDevice pacsDevice);

    
    
    
    
    
    OFCondition addPresentationContext(int presentationContextId, const QString &abstractSyntax, QList<const char*> transferSyntaxList);

    
    
    
    T_ASC_Network* initializeAssociationNetwork(PACSServiceToRequest modality);

    
    void getTransferSyntaxForFindOrMoveConnection(const char *transferSyntaxes[3]);

private:
    PacsDevice m_pacs;
    
    
    T_ASC_Network *m_associationNetwork;
    
    T_ASC_Parameters *m_associationParameters;
    
    T_ASC_Association *m_dicomAssociation;
};
};
#endif
