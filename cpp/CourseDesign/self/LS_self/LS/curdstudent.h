#ifndef CURDSTUDENT_H_INCLUDED
#define CURDSTUDENT_H_INCLUDED
#include"header.h"
#include"book.h"
class CURDS
{
public:
      Student a[50];
      Student c;
public:
      CURDS();
      ~CURDS();
      void readStu();
      void createStu();
      void updateStu();
      void deleteStu();
      void showbaForm();
      void showBorrowBook();
};

#endif // CURD_H_INCLUDED



