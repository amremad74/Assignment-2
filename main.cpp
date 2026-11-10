// #include <iostream>
// #include <iomanip>
// #include <string>
// #include "Machine.h"
// using namespace std;
// void Print_Choices()
// {
//     cout<<"\n===== Vole Machine Program =====\n\n";
//     cout<<"[1] Load program from file \n";
//     cout<<"[2] Run Program\n";
//     cout<<"[3] Show registers\n";
//     cout<<"[4] Show memory\n";
//     cout<<"[5] Reset machine\n";
//     cout<<"[0] Exit Program\n";
//     cout<<"\n Choice : \n";
// }
// int main()
// {
//     Machine machine;
//     int choice;
//     do
//     {
//         Print_Choices();
//         while (!(cin>>choice) || choice>5 || choice<0)
//         {
//             cin.clear();
//             cin.ignore(10000,'\n');
//             cout<<"Invalid Option Please try again\n";
//             Print_Choices();
//         }
//         switch (choice)
//         {
//         case 1:
//             {
//                 string file_name;
//                 cout<<"Please enter file name : ";
//                 cin>>file_name;
//                 machine.Reset();
//                 if (machine.Load_Program(file_name))
//                     cout<<"Program loaded successfully\n";
//                 else
//                 {
//                     cout<<"Could not load the program\n";
//                     cout<<"Please try again\n";
//                 }
//                 break;
//             }
//         case 2:
//             {
//                 machine.Set_PC(0);
//                 machine.Run();
//                 break;
//             }
//         case 3:
//             {
//                 for (int i=0; i<16; i++)
//                 {
//                     cout<<'R'<<hex<<uppercase<<i<<" = "
//                     <<setw(2)<<setfill('0')
//                     <<int(machine.Get_Register().read(i))<<dec<<"\n";
//                 }
//                 break;
//             }
//         case 4:
//             for (int i=0; i<256; i++)
//             {
//                 cout<<setw(2)<<setfill('0')<<hex<<uppercase<<
//                     int(machine.Get_Memory().read(i))<<dec<<" ";
//
//                 if ((i+1)%16==0)
//                     cout<<"\n";
//             }
//             break;
//         case 5:
//             {
//                 machine.Reset();
//                 cout<<"Machine reset.\n";
//                 break;
//             }
//         case 0:
//             {
//                 cout<<"Good Bye\n";
//                 break;
//             }
//         }
//     } while (choice!=0);
// }
