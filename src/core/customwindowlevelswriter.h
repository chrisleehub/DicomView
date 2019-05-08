#ifndef DVIEWCUSTOMWINDOWLEVELSWRITER_H
#define DVIEWCUSTOMWINDOWLEVELSWRITER_H

class QString;

namespace dview {

 
                                                                        
                                          
   
class CustomWindowLevelsWriter {

public:
    CustomWindowLevelsWriter();

    ~CustomWindowLevelsWriter();

    
    void write();

private:
    
    QString getPath();

private:
};

}

#endif
