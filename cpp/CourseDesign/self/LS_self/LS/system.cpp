#include"header.h"
#include"system.h"
using namespace std;
System::System(){}
System::~System(){}

void System::openingTime()
{
      cout<<"早上8：00开馆";
      system("pause");
}
void System::endingTime()
{
      cout<<"晚上10：00闭馆";
      system("pause");
}
void System::Notice()
{
      cout<< "1、入馆读者主动出示“两码一证”（健康码、行程码、新冠疫苗接种凭证），配合工作人员进行体温检测和实名登记工作。健康码为绿码，体温低于37.3℃，近期无中高风险地区旅居史且已经全程接种新冠疫苗者方可入馆。\n";
      cout<<"2、在馆期间须全程佩戴口罩，请勿随意丢弃废弃口罩、一次性手套等防疫物品。存包柜暂停使用，不得在馆内就餐。\n";
      cout<<"3、建议入馆读者尽量避开上午、下午开馆人流集中时段，入馆后遵守馆内秩序，保持不低于1米的安全社交距离，避免人员聚集。\n";
      cout<<"4、入馆时请配合工作人员做好随身携带物品的安全检查。\n";
      cout<<"5、目前图书馆仅提供咨询与借还服务，阅览、自修等服务暂时停止，请各位读者尽量减少在馆内停留时间。\n";
            system("pause");
}
void System::RecoBook()
{
      cout<<"《爱的博弈》 约翰•戈特曼；娜恩•西尔弗\n";
      cout<<"《拥抱你的内在小孩》 Krishnananda Trobe、Amana Trobe\n";
      system("pause");
}
