#include<iostream>
#include "Image_Class.h"
using namespace std;


Image BlackAndWhite(Image i1)
{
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
    return i1;

}

Image RotateImage(Image image1)
{
    cout<<"Which degree rotation do you prefer?\n";
    cout<<"for 90 clock wise  : 1\n";
    cout<<"for 180 clock wise : 2\n";
    cout<<"for 270 clock wise : 3\n";
    short degree ; cin>>degree;


    switch (degree)
    {
    case 1 :
        {
            Image image2(image1.height,image1.width);
            for (int j1=0 ,i2=0; i2<image2.height-1; j1++ ,i2++)
            {
                for (int i1=image1.height-1,j2=0; j2<image2.width; i1--, j2++)
                {
                    for (int k=0; k<3; k++)
                    {
                        image2(j2,i2,k)=image1(j1,i1,k);

                    }
                }
            }
            return image2;
        }

    case 2 :
        {
            Image image2(image1.width,image1.height);
            for (int i1=image1.height-1 ,i2=0; i2<image2.height; i1-- ,i2++)
            {
                for (int j1=image1.width-1,j2=0; j2<image2.width; j1--, j2++)
                {
                    for (int k=0; k<3; k++)
                    {
                        image2(j2,i2,k)=image1(j1,i1,k);

                    }
                }
            }
            return image2;
        }
    case 3:
        {
            Image image2(image1.height,image1.width);
            for (int j1=image1.width-1 ,i2=0; i2<image2.height; j1-- ,i2++)
            {
                for (int i1=0, j2=0; j2<image2.width; i1++, j2++)
                {
                    for (int k=0; k<3; k++)
                    {
                        image2(j2,i2,k)=image1(j1,i1,k);

                    }
                }
            }
            return image2;
        }
    }
}

int main()
{
    Image i1 ("i1.jpg");
    int n; cin>>n;
    if (n==1)
        BlackAndWhite(i1).saveImage("i1.jpg");
    else
        RotateImage(i1).saveImage("i1.jpg");

}