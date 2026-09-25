#include <iostream>
#include "Image_Class.h"
using namespace std;

int main()
{
    cout<<"Which degree rotation do you prefer?\n";
    cout<<"for 90 clock wise  : 1\n";
    cout<<"for 180 clock wise : 2\n";
    cout<<"for 270 clock wise : 3\n";
    short degree ; cin>>degree;

    Image image1("t.jpg");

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
            cout<<"hello\n";
            image2.saveImage("i1.jpg");
            break;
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
                cout<<"hello\n";
                image2.saveImage("i1.jpg");
                break;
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
                cout<<"hello\n";
                image2.saveImage("i1.jpg");
                break;
            }
    }

}