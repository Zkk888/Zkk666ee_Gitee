#include <iostream>
#include <cstdlib>
#include<stdlib.h>
#include"initialize.h"
#include"menu.h"
#include"book.h"
#include"curd.h"
#include"student.h"
#include"curdstudent.h"
#include"system.h"
#include"admin.h"
#include"lore.h"
#include"curdadmin.h"
#include"header.h"
using namespace std;
int main()
{





      bool is_Admin(int *n);
      int user;
      int n;
      int choice1;
      int choice2;
      int choice3;
      int choice4;
      int choice5;
      int choice6;
      int choice7;
      int choice8;
      int success=1;
      Initialize ini;
      Menu menu;
      Book book;
      CURD curd;
      CURDS curds;
      CURDA curda;
      System sys;
      LORE lore;
      ini.initialize();
      //--------------------------------


      //-----------------------------------------------------


      menu.LoginMenu();
      cin>>choice1;
      getchar();

            do{

                  if(is_Admin(&user)){
                  menu.FirstMenu();
                  cin>>choice1;
                  getchar();
                  switch(choice1)
                  {
                        case 1:
                              {
                                                            menu.BookMenu();
                                                            cin>>choice2;
                                                            getchar();
                                                            switch(choice2)
                                                            {
                                                                  case 1:
                                                                        {
                                                                              menu.ShowBookMenu();
                                                                              cin>>choice3;
                                                                              getchar();
                                                                              switch(choice3)
                                                                              {
                                                                                    case 1: curd.showbaForm();break;
                                                                                    case 2: curd.showCrit();break;
                                                                              }
                                                                        break;
                                                                        }
                                                                  case 2:
                                                                        {
                                                                              curd.createBook();break;
                                                                        }
                                                                  case 3:
                                                                        {
                                                                              curd.updateBook();break;
                                                                        }
                                                                  case 4:
                                                                        {
                                                                              curd.deleteBook();break;
                                                                        }
                                                                  case 5:
                                                                        {
                                                                              curd.readBook();break;
                                                                        }

                                                            }
                                                            break;
                                                      }
                                                case 2:
                                                      {
                                                            menu.StudentMenu();
                                                            cin>>choice4;
                                                            getchar();
                                                            switch(choice4)
                                                            {
                                                                  case 1:curds.updateStu();break;
                                                                  case 2:curds.readStu();break;
                                                                  case 3:curds.showBorrowBook();break;
                                                                  case 4:curds.createStu();break;
                                                                  case 5:curds.deleteStu();break;
                                                            }
                                                      }
                                                case 3: menu.SetMenu();
                                                {
                                                      cin>>choice5;
                                                            getchar();
                                                            switch(choice5)
                                                            {
                                                                  case 1:
                                                                        {
                                                                              menu.SystemMenu();
                                                                              cin>>choice6;
                                                                              getchar();
                                                                              switch(choice6)
                                                                              {
                                                                                    case 1:
                                                                                          {
                                                                                                sys.openingTime();
                                                                                                sys.endingTime();
                                                                                                break;
                                                                                          }
                                                                                    case 2:
                                                                                          {
                                                                                                sys.Notice();
                                                                                                break;
                                                                                          }
                                                                                    case 3:
                                                                                          {
                                                                                                sys.RecoBook();
                                                                                                break;
                                                                                          }
                                                                                    case 4:
                                                                                          {
                                                                                                break;
                                                                                          }

                                                                              }
                                                                              break;
                                                                        }
                                                                  case 2:
                                                                        {
                                                                              menu.adminMenu();
                                                                              cin>>choice7;
                                                                              getchar();
                                                                              switch(choice7)
                                                                              {
                                                                                    case 1:
                                                                                          {
                                                                                                curda.createAdm();
                                                                                                break;
                                                                                          }
                                                                                    case 2:
                                                                                          {
                                                                                                curda.deleteAdm();
                                                                                                break;
                                                                                          }
                                                                                    case 3:
                                                                                          {
                                                                                                curda.readAdm();
                                                                                                break;
                                                                                          }
                                                                                    case 4:
                                                                                          {
                                                                                                curda.updateAdm();
                                                                                                break;
                                                                                          }
                                                                              }
                                                                              break;
                                                                        }
                                                                  case 3:
                                                                        {
                                                                              menu.LoReMenu();
                                                                              curda.showbaForm();                                                                  break;
                                                                        }
                                                            }
                                                }
                  }

            }else{cout<<endl;
				cout<<"Password error";
				system("pause");
                  }
            }while(success);

}




