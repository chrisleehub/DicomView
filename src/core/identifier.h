#ifndef DVIEWIDENTIFIER_H
#define DVIEWIDENTIFIER_H

#include <iostream>

namespace dview {

 
                                       
   
class Identifier {
public:
    
    Identifier();
    Identifier(int id);

    
    Identifier(const Identifier &id);

    ~Identifier();

    
    void setValue(int newId);
    
    bool isNull();

    int getValue() const
    {
        return m_id;
    }

    bool operator != (const Identifier &identifier);
    bool operator==(const Identifier &id);

    bool operator <=(const Identifier &id);
    bool operator >(const Identifier &id);
    bool operator >=(const Identifier &id);
    bool operator <(const Identifier &id) const;
    Identifier& operator =(const Identifier &id);
    Identifier& operator=(int id);
    Identifier operator+(const Identifier &id);
    Identifier operator+(int id);
    Identifier operator+=(const Identifier &id);
    Identifier operator+=(int id);
    Identifier operator-(const Identifier &id);
    Identifier operator-(int id);
    Identifier operator-=(const Identifier &id);
    Identifier operator-=(int id);

    friend std::ostream& operator << (std::ostream &out, const Identifier &id);
    friend bool operator==(const Identifier &id1, const Identifier &id2);
    friend unsigned int qHash(const Identifier &id);

private:
    int m_id;
};

};

#endif
