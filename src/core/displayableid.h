#ifndef DVIEWDISPLAYABLE_H
#define DVIEWDISPLAYABLE_H

#include <QList>
#include <QString>

namespace dview {

 
                                                                                                                                                                  
                                                                                                                                                         
                                            

                                 
                                                 
         
                                    

                                          

                                                  

             
            

   
class DisplayableID {

public:
    explicit DisplayableID(const QString &id, const QString &name = QString());

    ~DisplayableID();

    QString getID() const
    {
        return m_id;
    }
    QString getLabel() const
    {
        return m_name;
    }

    friend inline bool operator==(const DisplayableID &, const DisplayableID &);
    friend inline bool operator!=(const DisplayableID &, const DisplayableID &);
    friend inline bool operator<(const DisplayableID &, const DisplayableID &);
    friend inline bool operator>(const DisplayableID &, const DisplayableID &);

private:
    QString m_id;
    QString m_name;

};

typedef QList<DisplayableID> DisplayableIDList;

}

#endif
