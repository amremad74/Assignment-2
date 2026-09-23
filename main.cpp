#include<iostream>
#include "Image_Class.h"
using namespace std;
int main()
{
    Image i1 ("i4.png");
    for (int i=0 ; i<i1.height ; i++)
    {
        for (int j=0,a=i1.width-1; j<a; j++,a--)
        {
            for (int k=0; k<3;k++)
            {
                i1(a,i,k)=i1(j,i,k);
            }
        }
    }
    i1.saveImage("i2.png");
    cout<<"Hello      World\n";
}