#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include<iomanip>

#define GREEN "\033[32m"
#define RED "\033[31m"
#define YELLOW "\033[33m"
#define PINK "\033[35m"
#define BLUE "\033[34m"
#define RESET "\033[0m"

using namespace std;
class book{
    public:

    int bookId;
    string title;
    string author;
    bool available_status;

    book(){
        //bookId = 0;
        title = "";
        author = "";
        available_status = true;
    }

};

class user{
    public:
    int userId;
    string userName;
    string status;
    string role;
    vector<int>List_of_books;

    user(){
        //userId = 0;
        userName = "";
        status = "";
        role="reader";
    }
};

class Library{
    vector<book>v;
    vector<user>ur;
    
    public:

    //------------------case insensititve--------------
    string toLowerCase(string s){
        for(auto &ch : s){
            ch = tolower(ch);
        }
        return s;
    }
    //------------------case insensititve--------------

    void addBook(string x,string y, user &currentUser){
        book new_book;
        new_book.title = x;
        new_book.author = y;
        
        //----------------bookId generation------------------
        int uniqueId = -1;
        for(int i=0;i<v.size();i++){
            uniqueId = v[i].bookId;
        }
        new_book.bookId = uniqueId+1;
        //----------------bookId generation------------------
        
        if(toLowerCase(currentUser.role) == toLowerCase("admin")){
            v.push_back(new_book);
            cout<< GREEN <<new_book.title<<" is added successfully"<< RESET <<endl;
        }
        else{
            cout<< RED <<"Access denied"<< RESET <<endl;
        }
    }

    void removeBook(int id, user &currentUser){
        
        if(toLowerCase(currentUser.role) == toLowerCase("admin")){
            for(int i=0;i<v.size();i++){
                if(v[i].bookId == id){
                    v.erase(v.begin()+i);
                    cout<< PINK <<v[i].title<<" is removed successfully"<< RESET <<endl;
                    break;
                }
            }
        }
        else{
            cout<< RED <<"Access denied"<< RESET <<endl;
        }
    }

    void issueBook(string name,string work,int id){
        user new_user;
        new_user.userName = name;
        new_user.role = work;

        bool flag = false;
        for(int i=0;i<ur.size();i++){
            if(toLowerCase(ur[i].userName) == toLowerCase(new_user.userName)){
                flag = true;
                break;
            }
        }
        
        //------------------when new user is getting a book---------------
        if(flag == false){

            //----------------userId generation------------------
            int uniqueId = -1;
            for(int i=0;i<ur.size();i++){
                uniqueId = ur[i].userId;
            }
            new_user.userId = uniqueId+1;
            //----------------userId generation------------------
            bool bookFound = false;
            for(int i=0;i<v.size();i++){
                if(v[i].bookId == id && v[i].available_status == true){
                    v[i].available_status = false;
                    new_user.status = "borrowed";
                    new_user.List_of_books.push_back(id);
                    bookFound = true;
                    cout<< YELLOW <<"A book "<<v[i].title<<" is isuued successfully to "<<new_user.userName<< RESET <<endl;
                    break;
                }
            }
            if(bookFound == false){
                cout<< RED <<"The book is unavailable in library"<< RESET <<endl;
            }
            ur.push_back(new_user);
          
        } else{ //------------------------- when user already exists----------------
            for(int i=0;i<ur.size();i++){
                if(toLowerCase(ur[i].userName) == toLowerCase(new_user.userName)){
                    bool bookFound = false;
                    for(int j=0;j<v.size();j++){
                        if(v[j].bookId == id && v[j].available_status == true){
                            v[j].available_status = false;
                            ur[i].status = "borrowed";
                            ur[i].List_of_books.push_back(id);
                            bookFound = true;
                            cout<< YELLOW <<"A book "<<v[j].title<<" is isuued successfully to "<<ur[i].userName<< RESET <<endl;
                            break;
                        }
                    }
                    if(bookFound == false){
                        cout<< RED <<"The book is unavailable in library"<< RESET <<endl;
                    }
                    break; 
                }
            }
        }
    }

    void returnBook(string name,int id){
        user new_user;
        new_user.userName = name;

        for(int i=0;i<ur.size();i++){
            if(toLowerCase(ur[i].userName) == toLowerCase(new_user.userName)){
                for(int j=0;j<v.size();j++){
                    if(v[j].bookId == id){
                        v[j].available_status = true;
                        
                        for(int k=0;k<ur[i].List_of_books.size();k++){
                            if(ur[i].List_of_books[k] == id){
                                ur[i].List_of_books.erase(ur[i].List_of_books.begin()+k);
                                break;
                            }
                        }

                        if(ur[i].List_of_books.empty()){
                            ur[i].status = "returned";
                        }
                        break;
                    }
                    
                }
            }
        }
    }

    bool searchBook(string bookAuthor,string bookTitle){

        for(int i=0;i<v.size();i++){
            if(toLowerCase(v[i].author) == toLowerCase(bookAuthor) && toLowerCase(v[i].title) == toLowerCase(bookTitle)){
                cout<< BLUE <<"The book "<<bookTitle<<" is available"<< RESET <<endl;
                return true;
            }
        }
        return false;
    }

    void saveData(){
        ofstream file("books.txt");
        for(int i=0;i<v.size();i++){
            file<<"bookId: "<<v[i].bookId<<endl;
            file<<"title: "<<v[i].title<<endl;
            file<<"author: "<<v[i].author<<endl;
            file<<"available: "<<v[i].available_status<<endl;
            file<<endl;
        }
        file.close();
    }

    void saveUsers(){
        ofstream file("users.txt");
        for(int i=0;i<ur.size();i++){
            file<<"userId: "<<ur[i].userId<<endl;
            file<<"userName: "<<ur[i].userName<<endl;
            file<<"role: "<<ur[i].role<<endl;
            file<<"status: "<<ur[i].status<<endl;
            file<<"List_of_books: ";
            for(int k=0;k<ur[i].List_of_books.size();k++){
                file<<ur[i].List_of_books[k]<<" ";
            }file<<endl;
            file<<endl;
        }
        file.close();
    }

    void displayBooks(){
        // for(int i=0;i<v.size();i++){
        //     cout<<"bookId: "<<v[i].bookId<<endl;
        //     cout<<"title: "<<v[i].title<<endl;
        //     cout<<"author: "<<v[i].author<<endl;
        //     cout<<"available: "<<v[i].available_status<<endl;
        //     cout<<endl;
        // }
        cout << "--------------------------------------------------------------------------\n";
        cout << left << setw(10) << "bookId"
            << setw(25) << "title"
            << setw(25) << "author"
            << setw(12) << "status" << endl;
        cout << "--------------------------------------------------------------------------\n";

        for (int i = 0; i < v.size(); i++) {
            cout << left << setw(10) << v[i].bookId
                << setw(25) << v[i].title
                << setw(25) << v[i].author;


            if (v[i].available_status)
                cout << GREEN << setw(12) << "Available" << RESET << endl;
            else
                cout << RED << setw(12) << "Issued" << RESET << endl;
        }

        cout << "--------------------------------------------------------------------------\n";
    }

    void displayUser(user currentUser){
        if(toLowerCase(currentUser.role) == toLowerCase("admin")){
            // for(int i=0;i<ur.size();i++){
            //     cout<<"userId: "<<ur[i].userId<<endl;
            //     cout<<"userName: "<<ur[i].userName<<endl;
            //     cout<<"role: "<<ur[i].role<<endl;
            //     cout<<"status: "<<ur[i].status<<endl;
            //     cout<<"List_of_books: ";
            //     for(int k=0;k<ur[i].List_of_books.size();k++){
            //         cout<<ur[i].List_of_books[k]<<" ";
            //     }cout<<endl;
            //     cout<<endl;
            // }

            cout << "-----------------------------------------------------------------------------\n";
            cout << left << setw(10) << "userId"
                << setw(18) << "userName"
                << setw(18) << "role"
                << setw(18) << "status" 
                << setw(12) << "List_of_books" << endl;
            cout << "-----------------------------------------------------------------------------\n";

            for(int i=0;i<ur.size();i++){
                cout<< left <<setw(10) << ur[i].userId
                    << setw(18) << ur[i].userName
                    << setw(18) << ur[i].role
                    << setw(18) << ur[i].status;

                    for(int k=0;k<ur[i].List_of_books.size();k++){
                        cout<< GREEN << ur[i].List_of_books[k] << " " << RESET;
                    }cout<<endl;       
            }
            cout << "------------------------------------------------------------------------------\n";

        }else{
            cout<< RED <<"Access denied"<< RESET<< endl;
        }
    }
};

int main(){

    user new_user;
    new_user.userName = "rahul";
    new_user.role = "admin";
    
    string x = "M Premchandra";
    string y =  "Hindi Sahity";

    Library new_library;

    new_library.addBook(y,x,new_user);
    new_library.addBook("C++"," Bjarne Stroustrup",new_user);
    new_library.addBook("JavaScript","Brendan Eich",new_user);
    new_library.addBook("Python","Guido van Rossum",new_user);

    //new_library.removeBook(0,new_user);

    new_library.displayBooks();
    
    new_library.issueBook("Ram","reader",3);
    new_library.issueBook("Shivam","reader",1);
    new_library.issueBook("Tanish","reader",2);
    
    new_library.issueBook("ram","reader",0);

    new_library.displayUser(new_user);

}