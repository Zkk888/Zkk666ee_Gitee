#ifndef CURD_H_INCLUDED
#define CURD_H_INCLUDED
#include"header.h"
#include"student.h"
class CURD
{
public:
      Book a[50];
      Book c;
public:
      CURD();
      ~CURD();
      void readBook();
      void createBook();
      void updateBook();
      void deleteBook();
      void showbaForm();
      void showCrit();
};

#endif // CURD_H_INCLUDED
