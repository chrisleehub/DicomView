#ifndef DVIEWREPOSITORY_H
#define DVIEWREPOSITORY_H

#include "repositorybase.h"
#include "identifier.h"
#include <QMap>

namespace dview {

template< typename ItemType >
class Repository : public RepositoryBase {
public:
    
    Repository() : RepositoryBase()
    {
        m_nextIdentifierNumber = 0;
    }

    
    ~Repository();

    
    
    Identifier addItem(ItemType *item);

    
    ItemType* getItem(const Identifier &id) const;

    
    QList<ItemType*> getItems() const;

    
    void removeItem(const Identifier &id);

    
    int getNumberOfItems() const;

    
    QList<Identifier> getIdentifiers() const;

    
    void cleanUp();

private:
    typedef QMap<Identifier, ItemType*> ItemListType;
    typedef typename ItemListType::const_iterator ItemListIteratorType;

    
    ItemListType m_itemList;

    
    int m_nextIdentifierNumber;
};

};  

#include "repository.cpp"

#endif
