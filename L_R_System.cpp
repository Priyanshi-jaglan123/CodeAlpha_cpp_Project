#include<iostream>
#include<fstream>
#include<string>
using namespace std;

void registration(){
    string username, password;
    cout << "\n===== User Registration =====\n";
    cout << "Enter Username: ";
    cin >> username;
    // getline(cin, username);
    cout << "Enter Password: ";
    // getline(cin, password);
    cin >> password;
    // cin.ignore();

     // Validate input
    if (username.empty() || password.empty())
    {
        cout << "Username and Password cannot be empty.\n";
        return;
    }
    // check pre existing user
    ifstream file("RegistrationData.txt");   // reading on a file

    string ur,pw;
    if(file){
        while(file>>ur>>pw){
            if (ur == username)
            {
                cout << "Error: Username already exists.\n";
                file.close();
                return;
            }

        }
    }
    file.close();

    // store new user 
    ofstream ofile("RegistrationData.txt",ios::app);   // writing on a file
    if(!ofile)
    {
    cout<<"Unable to open file."<<endl;
    return;
    }
    ofile<<username<<" "<<password<<endl;
    cout<<"Registration Successful!"<<endl;
    ofile.close();
}
void login(){
    string username, password;           
    cout << "\n===== User Login =====\n";
    cout << "Enter Username: ";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;
    ifstream ifile("RegistrationData.txt");   // reading on a file
    if(!ifile)
    {
    cout<<"No registered users found."<<endl;
    return;
    }
    string user,pass;
    bool found = false;
    while(ifile>>user>>pass){
        if (user == username  && pass == password)
        {
            found = true;
            break;
        }
        
        
    }
    ifile.close();

    if(found)
        cout<<"Login successfully ! "<<endl;
    else
        cout << "Invalid Username or Password.\n";
}
int main(){
     int choice;

    do
    {
        cout << "\n========== MENU ==========\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            registration();
            break;
         case 2:
            login();
            break;

        case 3:
            cout << "Thank you for using the system.\n";
            break;

        default:
            cout << "Invalid choice! Try again.\n";
            
        }

    } while (choice != 3);
    cout<<"Prints all users information : "<<endl;
    string user ,pass;
    ifstream file("RegistrationData.txt");
    if(file){
        int i =1;
        while(file>>user>>pass){
        cout<<i<<". "<<"Username : "<<user<<" \n "<<"Passward : "<<pass<<endl;
        i++;
        }
    }
    else
        cout<<"File not exists : "<<endl;
    file.close();
    return 0;
}