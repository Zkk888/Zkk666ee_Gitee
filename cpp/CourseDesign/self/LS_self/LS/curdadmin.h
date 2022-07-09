#ifndef CURDADMIN_H_INCLUDED
#define CURDADMIN_H_INCLUDED
#include"header.h"
#include"book.h"
class CURDA
{
public:
      Admin a[50];
      Admin c;
public:
      CURDA();
      ~CURDA();
      void readAdm();
      void createAdm();
      void updateAdm();
      void deleteAdm();
      void showbaForm();

};


#endif // CURD_H_INCLUDED



