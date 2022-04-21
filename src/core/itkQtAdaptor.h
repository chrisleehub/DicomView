                                                                                    
                                                                            
                                       
                                   
                           

                                                                                     
                                                                               
                                                                                     
                                                                                     
                                                                             
                                      

                                                                    
                    

                                                               
                                                                              

                                                                      
                                                                          
                                                                      
                                                                                      

#ifndef ITKQTADAPTOR
#define ITKQTADAPTOR


#include <QObject>
#include "itkObject.h"
#include "itkObjectFactory.h"
#include "itkCommand.h"


namespace itk {

                                                         
class QtTranslator : public QObject
{

  Q_OBJECT

public:
  QtTranslator() {}
  virtual ~QtTranslator() {}

signals:
  void Signal();

public slots:
  virtual void Slot() {};
  virtual void Slot(int) {};
  virtual void Slot(double) {};

};



                                                     
template <typename T>
class QtSlotAdaptor : public QtTranslator
{
  typedef  void (T::*TMemberFunctionVoidPointer)();
  typedef  void (T::*TMemberFunctionIntPointer)(int);
  typedef  void (T::*TMemberFunctionDoublePointer)(double);

public:
  QtSlotAdaptor():m_MemberFunctionVoid(0),
                  m_MemberFunctionInt(0),
                  m_MemberFunctionDouble(0) {}

  virtual ~QtSlotAdaptor() {}

                                    
  void SetCallbackFunction(T* object,
                           TMemberFunctionVoidPointer memberFunction)
    {
      m_This = object;
      m_MemberFunctionVoid = memberFunction;
    }

                                    
  void SetCallbackFunction(T* object,
                           TMemberFunctionIntPointer memberFunction)
    {
      m_This = object;
      m_MemberFunctionInt = memberFunction;
    }

                                    
  void SetCallbackFunction(T* object,
                           TMemberFunctionDoublePointer memberFunction)
    {
      m_This = object;
      m_MemberFunctionDouble = memberFunction;
    }

                                         
  void Slot()
  {
  if( m_MemberFunctionVoid )
    {
    ((*m_This).*(m_MemberFunctionVoid))();
    }
  }

                                         
  void Slot(int value)
  {
  if( m_MemberFunctionInt )
    {
    ((*m_This).*(m_MemberFunctionInt))(value);
    }
  }

                                         
  void Slot(double value)
  {
  if( m_MemberFunctionDouble )
    {
    ((*m_This).*(m_MemberFunctionDouble))(value);
    }
  }



protected:
  T* m_This;
  TMemberFunctionVoidPointer    m_MemberFunctionVoid;
  TMemberFunctionIntPointer     m_MemberFunctionInt;
  TMemberFunctionDoublePointer  m_MemberFunctionDouble;


};





                                                         
class QtSignalAdaptor : public QtTranslator
{
  typedef SimpleMemberCommand<QtSignalAdaptor> CommandType;

public:
  QtSignalAdaptor()
    {
    m_Command = CommandType::New();
    m_Command->SetCallbackFunction( this, & QtSignalAdaptor::EmitSignal );
    }

  virtual ~QtSignalAdaptor() {}

  CommandType * GetCommand()
    {
    return m_Command;
    }

  void EmitSignal()
    {
    emit Signal();
    }

private:
  CommandType::Pointer    m_Command;
};




} 

#endif
