#include<iostream>
#include "Image_Class.h"
using namespace std;
int main()
{
    Image i1 ("building.jpg");
    for (int i=0 ; i<i1.height ; i++)
    {
        for (int j=0; j<i1.width; j++)
        {
            unsigned avg=0;
            for (int k=0; k<3;k++)
            {
                avg+=i1(j,i,k);
            }
            avg/=3;
            if (avg>255/2)
                avg=255;
            else
                avg=0;

            for (int k=0; k<3; k++)
                i1(j,i,k)=avg;

        }
    }
    i1.saveImage("i2.jpg");
    cout<<"This is a Black And White Filter\n";
}