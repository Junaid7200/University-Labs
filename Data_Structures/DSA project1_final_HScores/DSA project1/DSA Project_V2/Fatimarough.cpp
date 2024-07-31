

// #include <iostream>
// #include "Includes/NAryTree.h"
// #include "Includes/Users.h"
// string studentclass;
// string UserType;
// string Studentname;
// using namespace std;

// //-------------------------------------------------Case-----------------------------------------------------------//
// bool isInteger(const string &input){
//     for( char const &c: input){
//         if(c < '0' || c > '9'){
//             return false;
//         }       
//     }
//     return true;
// }
// int stringToint(const string &input){
//     int number = 0;
//     for( char const &c : input){
//         number = number* 10 + ( c - '0');
//     }
//     return number;
// }
// //========================
// int classfinding(NAryTree &tree,string  strclassno){ 
//             while(true){
//             cout<<"Classes: "<<endl;
//             tree.DisplayClasses();
//             int size = tree.GetClassSize();
//             cout<<"Choose the class: ";
//             cin>>strclassno;
//             // exception
//                 if(!isInteger(strclassno)){
//                     cout<<"Invalid choice. Please enter valid input!"<<endl;
//                     continue;
//                 }
//                 int classNo = stringToint(strclassno);
//             // exception end
//             if(classNo < 0 || classNo > size){
//                 cout<<"Invalid input, Class not found"<<endl;
//             }
//             else{
//                 return classNo;
//             }
//             }
// }
// // ========================
// //-------------------------------------------------Authentication------------------------------------------------//
// bool Authentication(){
//     while (true) {
//         string choice;
//         int dummychoice;
//         cout << "Welcome to the Creditentials Dashboard!" << endl;
//         cout << "1. Sign Up" << endl;
//         cout << "2. Login" << endl;
//         cout << "3. Forgot Password" << endl;
//         cout << "4. Exit" << endl;
//         cout << "Enter your choice: ";
//         cin >> choice;
//         //exception
//         if(!isInteger(choice)){
//         cout<<"Invalid choice. Please enter valid input!"<<endl;
//         continue;
//         }
//         dummychoice = stringToint(choice);
//         //exception end
//         switch (dummychoice) {
//             case 1: {
//                 //Signing Up Case Handling
//                 string username, password, email, stdClass;
//                 cout << "Enter your username: ";
//                 cin >> username;
//                 cout << "Enter your password: ";
//                 cin >> password;
//                 cout << "Enter your email: ";
//                 cin >> email;
//                 if(UserType == "STD"){
//                 cout << "Enter your class: "; 
//                 cin >> stdClass;
//                 }
//                 studentclass = stdClass;
//                 if (signup(UserType,username, password, email, stdClass)) {
//                     // cout<<"Signup Successful"<<endl;
//                 }
//                 break;
//             }
//             case 2: {
//                 //login
//                 string username, password;
//                 cout << "Enter your username: ";
//                 cin >> username;
//                 Studentname = username;
//                 cout << "Enter your password: ";
//                 cin >> password;
//                 if(UserType == "Admin"){
//                     if(loginAdmin(username, password)){
//                         return true;
//                     }
//                     else{
//                         return false;
//                     }  
//                 }
//                 else if(UserType == "STD"){ 
//                     if(loginStd(username, password)) {
//                     return true;
//                     }
//                     else{
//                         return false;
//                     }
//                 }
//                 else{
//                     return false;
//                 }
//                 break;
//             }
//             case 3: {
//                 //Forgetting Password
//                 string email;
//                 cout << "Enter your registered email: ";
//                 cin >> email;
//                 if(forgotPassword(email)){
//                     cout<<"Password succesfully changed"<<endl;
//                 }
//                 else{
//                     cout<<"Password coudln't be reset"<<endl;
//                 }
//                 break;
//             }
//             case 4:
//                 cout << "Exiting program..." << endl;
//                 return false;
//             default:
//                 cout << "Invalid choice. Please try again." << endl;
//         }
//     }
//      return false;
// }    
// //----------------------------------------------------END-------------------------------------------------------//

// //-----------------------------------------------Student Access-------------------------------------------------//
// void StudentAccess(NAryTree& tree){
//     //If authentciation fails. Return to the main menu
//     if(!Authentication()){
//         return;
//     }
//     while(true){
//         int dummychoice;
//         string choice;
//         cout<<"Welcome to the Student Portal!"<<endl;
//         cout<<"1. Attempt a Random Quiz"<<endl;
//         cout<<"2. Attempt a Priority Quiz"<<endl;
//         cout<<"3. Change Username"<<endl;
//         cout<<"4. Return to the Main Menu"<<endl;
//         cout<<"Enter your choice: ";
//         cin>>choice;
//         //exception
//             if(!isInteger(choice)){
//                 cout<<"Invalid choice. Please enter valid input!"<<endl;
//                 continue;
//             }
//             dummychoice = stringToint(choice);
//         //exception end
//         //==============Change UserName==================
//         if(dummychoice == 3){
//             char ChangeUsername;
//             string OldUsername, Password, NewUsername;
//             cout << "Enter your old username: ";
//             cin >> OldUsername;
//             cout << "Enter your Password: ";
//             cin>>Password;
//             cout << "Enter the New Username: ";
//             cin >> NewUsername;
//             if (editUserName(OldUsername, Password, NewUsername)){
//                 cout<<"Username changed successful"<<endl;
//             }
//             else{
//                 cout<<"Username isn't changed";
//             }
//         }
//         else if(dummychoice == 2){
//             //==============Prioritized Quiz==================
//             string Subject;
//             int subNo,ChapterNo,chpNo, NumQuestions;
//             Student student(returnStudent(Studentname));
//             cout<<"Class "<<student.StdClass<<endl;
//             cout<<"Kindly choose the subject for quiz: "<<endl;
//             tree.DisplaySubjects(student.StdClass);
//             int size = tree.GetSubjectsSize(student.StdClass);
//             cout<<"Enter your choice:"<<" ";
//             cin>>subNo;
//             if(subNo < 0 || subNo > size){
//                 cout<<"Invalid input, Subject not found"<<endl;
//             }
//             else{
//             Subject = tree.GetSubject(student.StdClass, subNo);
//             }
//             cout<<"Kindly choose the Chapter for quiz: "<<endl;
//             tree.DisplayChapters(student.StdClass,Subject);
//             size = tree.GetChaptersSize(student.StdClass,Subject);
//             cout<<"Enter your choice:"<<" ";
//             cin>>chpNo;
//             if(chpNo < 0 || chpNo > size){
//                 cout<<"Invalid input, Chapter not found"<<endl;
//             }
//             else{
//                 ChapterNo = tree.GetChaptersNo(student.StdClass,Subject, chpNo);
//             }
//             cout<<"Enter the number of questions you want to attempt: ";
//             cin>>NumQuestions;
//             tree.PriorityQuiz(student.StdClass, Subject, ChapterNo, NumQuestions);
//         }
//         else if(dummychoice == 1){
//             //Leaving for Random quiz
//         }
//         else if(dummychoice == 4){
//             //EXIT
//             break;
//         }
//         else{
//             cout<<"Invalid choice. Please enter the valid input.\n"<<endl;
//         }
//     }
// }
// //----------------------------------------------------END-------------------------------------------------------//



// //--------------------------------------------------Admin Access-------------------------------------------------//
// void AdminAccess(NAryTree& tree){
//     //Same verification if user not found; Return to main menu
//     if(!Authentication()){
//         return ;
//     }
//     while(true){
//         int dummychoice;
//         string choice;
//         cout<<"Welcome to the Admin Dashboard!"<<endl;
//         cout<<"1. Add Class"<<endl;
//         cout<<"2. Delete Class"<<endl;
//         cout<<"3. Add Subject"<<endl;
//         cout<<"4. Delete Subject"<<endl;
//         cout<<"5. Add Chapter"<<endl;
//         cout<<"6. Delete Chapter"<<endl;
//         cout<<"7. Add Question"<<endl;
//         cout<<"8. Delete Question"<<endl;
//         cout<<"9. Return to the Main Menu"<<endl;
//         cout<<"Enter your choice: ";
//         cin>>choice;
//         //exception
//             if(!isInteger(choice)){
//                 cout<<"Invalid choice. Please enter valid input!"<<endl;
//                 continue;
//             }
//             dummychoice = stringToint(choice);
//         //exception end
//         if(dummychoice == 1){
//             //==============Inserting Class==================
//             string ClassId;
//             tree.DisplayClasses();
//             cout<<"Enter new Class: ";
//             cin>>ClassId;
//             if(tree.FindClass(ClassId)){
//                 cout<<"The class you entered already exists!"<<endl;
//             }
//             else{
//                 tree.InsertClass(ClassId);
//                 cout<<"Class"<<ClassId<<" has been added successfully!"<<endl;
//             }
//         }
//         else if(dummychoice == 2){
//             //==============Deleting Class==================
//             string ClassId;
//             tree.DisplayClasses();
//             cout<<"Enter the ClassID you want to delete: ";
//             cin>> ClassId;
//             if(!tree.FindClass(ClassId)){
//                 cout<<"The class you entered does not exist!"<<endl;
//             }
//             else{
//                 tree.DeleteClass(ClassId);
//                 cout<<"Class"<<ClassId<<" has been deleted successfully!"<<endl;
//             }
//         }
//         else if(dummychoice == 3){
//             //==============Inserting Subject==================
//             string Class, Subject, strclassno;
//             int classNo;
//             // cout<<"Classes: "<<endl;
//             // tree.DisplayClasses();
//             // int size = tree.GetClassSize();
//             // cout<<"Choose the class: ";
//             // cin>>strclassno;
//             // classNo = classfinding(strclassno);
//             // // exception
//             //     if(!isInteger(strclassno)){
//             //         cout<<"Invalid choice. Please enter valid input!"<<endl;
//             //         continue;
//             //     }
//             //     classNo = stringToint(strclassno);
//             // // exception end
//             // if(classNo < 0 || classNo > size){
//             //     cout<<"Invalid input, Class not found"<<endl;
//             // }
//             // else{
//                 classNo = classfinding(tree, strclassno);
//                 Class = tree.Getclass(classNo);
//                 tree.DisplaySubjects(Class);
//                 cout<<"Enter the new subject: "<<endl;
//                 cin>>Subject;
//                 if(tree.FindSubject(Class,Subject)){
//                     cout<<"The subject you entered already exists!"<<endl;
//                 }
//                 else{
//                     tree.InsertSubjects(Class,Subject);
//                     cout<<Subject<<" has been added successfully to subjects!"<<endl;
//                 }
//             // }
//         }
//         else if(dummychoice == 4){
//             //==============Deleting Subject==================
//             string Class, Subject,strclassno, strSubNo;
//             int classNo ,subjectNo;
//             cout<<"Classes: "<<endl;
//             tree.DisplayClasses();
//             int size = tree.GetClassSize();
//             cout<<"Choose the class: ";
//             cin>>strclassno;
//             // exception
//                 if(!isInteger(strclassno)){
//                     cout<<"Invalid choice. Please enter valid input!"<<endl;
//                     continue;
//                 }
//                 classNo = stringToint(strclassno);
//             // exception end
//             if(classNo < 0 || classNo > size){
//                 cout<<"Invalid input, Class not found"<<endl;
//             }
//             else{
//                 Class = tree.Getclass(classNo);
//                 cout<<"Subject: "<<endl;
//                 tree.DisplaySubjects(Class);
//                 int subsize = tree.GetSubjectsSize(Class);
//                 cout<<"Choose the subject you want to delete: "<<endl;
//                 cin>>strSubNo;
//                 // exception
//                     if(!isInteger(strSubNo)){
//                         cout<<"Invalid choice. Please enter valid input!"<<endl;
//                         continue;
//                     }
//                     subjectNo = stringToint(strSubNo);
//                 // exception end
//                 if(subjectNo < 0 || subjectNo > subsize){
//                     cout<<"Invalid input, Subject not found"<<endl;
//                 }else{
//                     Subject = tree.GetSubject(Class,subjectNo);
//                     tree.DeleteSubject(Class,Subject);
//                     cout<<Subject<<" has been deleted successfully!"<<endl;
//                 }
//             }
//         }
//         else if(dummychoice == 5){
//         //==============Inserting Chapters==================
//             string Class, Subject, strclassno, strSubNo;
//             int classNo, subjectNo, Chapter;
//             cout<<"Classes: "<<endl;
//             tree.DisplayClasses();
//             int size = tree.GetClassSize();
//             cout<<"Choose the class: ";
//             cin>>strclassno;
//             // exception
//                 if(!isInteger(strclassno)){
//                     cout<<"Invalid choice. Please enter valid input!"<<endl;
//                     continue;
//                 }
//                 classNo = stringToint(strclassno);
//             // exception end
//             if(classNo < 0 || classNo > size){
//                 cout<<"Invalid input, Class not found"<<endl;
//             }
//             else{
//                 Class = tree.Getclass(classNo);
//                 cout<<"Subjects: "<<endl;
//                 tree.DisplaySubjects(Class);
//                 int subsize = tree.GetSubjectsSize(Class);
//                 cout<<"Choose the subject: ";
//                 cin>>strSubNo;
//                 // exception
//                     if(!isInteger(strSubNo)){
//                         cout<<"Invalid choice. Please enter valid input!"<<endl;
//                         continue;
//                     }
//                     subjectNo = stringToint(strSubNo);
//                 // exception end
//                 if(subjectNo < 0 || subjectNo > subsize){
//                     cout<<"Invalid input, Subject not found"<<endl;
//                 }
//                 else{
//                     Subject = tree.GetSubject(Class,subjectNo);
//                     tree.DisplayChapters(Class,Subject);
//                     cout<<"Enter the new chapter you want to add: ";
//                     cin>>Chapter;
//                     if(tree.FindChapter(Class,Subject,Chapter)){
//                         cout<<"The chapter you entered already exists!"<<endl;
//                     }
//                     else{
//                         tree.InsertChapters(Class,Subject,Chapter);
//                         cout<<"Chapter"<<Chapter<<" has been added successfully!"<<endl;
//                     }
//                 }
//             }
//         }   
//         else if(dummychoice == 6){
//         //==============Deleting Chapters==================
//             string Class, Subject,strclassno, strSubNo, strChpNo;
//             int classNo, subjectNo, Chapter, chapterNo;
//             cout<<"Classes: "<<endl;
//             tree.DisplayClasses();
//             int size = tree.GetClassSize();
//             cout<<"Choose the class: ";
//             cin>>strclassno;
//             // exception
//                 if(!isInteger(strclassno)){
//                     cout<<"Invalid choice. Please enter valid input!"<<endl;
//                     continue;
//                 }
//                 classNo = stringToint(strclassno);
//             // exception end
//             if(classNo < 0 || classNo > size){
//                 cout<<"Invalid input, Class not found"<<endl;
//             }
//             else{
//                 Class = tree.Getclass(classNo);
//                 cout<<"Subjects: "<<endl;
//                 tree.DisplaySubjects(Class);
//                 int subsize = tree.GetSubjectsSize(Class);
//                 cout<<"Choose the subject: ";
//                 cin>>strSubNo;
//                 // exception
//                     if(!isInteger(strSubNo)){
//                         cout<<"Invalid choice. Please enter valid input!"<<endl;
//                         continue;
//                     }
//                     subjectNo = stringToint(strSubNo);
//                 // exception end
//                 if(subjectNo < 0 || subjectNo > subsize){
//                     cout<<"Invalid input, Subject not found"<<endl;
//                 }
//                 else{
//                     Subject = tree.GetSubject(Class,subjectNo);
//                     cout<<"Chapters: "<<endl;
//                     tree.DisplayChapters(Class,Subject);
//                     int chpsize = tree.GetChaptersSize(Class,Subject);
//                     cout<<"Choose the chapter: ";
//                     cin>>strChpNo;
//                     // exception
//                         if(!isInteger(strChpNo)){
//                             cout<<"Invalid choice. Please enter valid input!"<<endl;
//                             continue;
//                         }
//                         chapterNo = stringToint(strChpNo);
//                     // exception end
//                     if( chapterNo < 0 || chapterNo > chpsize){
//                         cout<<"Invalid input, Chapter not found"<<endl;
//                     }
//                     else{
//                         Chapter = tree.GetChaptersNo(Class,Subject,chapterNo);
//                         tree.DeleteChapter(Class, Subject, chapterNo);
//                         cout<<"Chapter"<<Chapter<<" has been deleted successfully!"<<endl;
//                     }
//                 }
//             }
//         }
//         else if(dummychoice == 7){
//         //==============Inserting Questions==================
//             string Class, Subject,strclassno, strSubNo, strChpNo;
//             int classNo, subjectNo, Chapter, chapterNo;
//             cout<<"Classes: "<<endl;
//             tree.DisplayClasses();
//             int size = tree.GetClassSize();
//             cout<<"Choose the class: ";
//             cin>>strclassno;
//             // exception
//                 if(!isInteger(strclassno)){
//                     cout<<"Invalid choice. Please enter valid input!"<<endl;
//                     continue;
//                 }
//                 classNo = stringToint(strclassno);
//             // exception end
//             if(classNo < 0 || classNo > size){
//                 cout<<"Invalid input, Class not found"<<endl;
//             }
//             else{
//                 Class = tree.Getclass(classNo);
//                 cout<<"Subjects: "<<endl;
//                 tree.DisplaySubjects(Class);
//                 int subsize = tree.GetSubjectsSize(Class);
//                 cout<<"Choose the subject: ";
//                 cin>>strSubNo;
//                 // exception
//                     if(!isInteger(strSubNo)){
//                         cout<<"Invalid choice. Please enter valid input!"<<endl;
//                         continue;
//                     }
//                     subjectNo = stringToint(strSubNo);
//                 // exception end
//                 if(subjectNo < 0 || subjectNo > subsize){
//                     cout<<"Invalid input, Subject not found"<<endl;
//                 }
//                 else{
//                     Subject = tree.GetSubject(Class,subjectNo);
//                     cout<<"Chapters: "<<endl;
//                     tree.DisplayChapters(Class,Subject);
//                     int chpsize = tree.GetChaptersSize(Class,Subject);
//                     cout<<"Choose the chapter: ";
//                     cin>>strChpNo;
//                     // exception
//                         if(!isInteger(strChpNo)){
//                             cout<<"Invalid choice. Please enter valid input!"<<endl;
//                             continue;
//                         }
//                         chapterNo = stringToint(strChpNo);
//                     // exception end
//                     if( chapterNo < 0 || chapterNo > chpsize){
//                         cout<<"Invalid input, Chapter not found"<<endl;
//                     }
//                     else{
//                         Chapter = tree.GetChaptersNo(Class,Subject,chapterNo);
//                         string Question, CorrectAnswer, options[4];
//                         int priority;
//                         cout<<"Enter the new Question: ";
//                         cin.ignore();
//                         getline(cin, Question);
//                         for(int i = 0 ; i< 4; i++){
//                             cout<<"Enter the option" << i+1 <<": ";
//                             getline(cin, options[i]);
//                         }
//                         cout<<"Enter the correct answer of the question: "<<endl;
//                         getline(cin, CorrectAnswer);
//                         cout<<"Enter the priority of the question: ";
//                         cin>>priority;
//                         tree.InsertQuestions(Class, Subject, chapterNo, 1, Question, options[0], options[1], options[2], options[3], CorrectAnswer, priority);
//                         cout<<"The Question has been added successfully!"<<endl;
//                     }
//                 }
//             }
//         }
//         else if (dummychoice == 8){
//         //==============Deleting Questions==================
//             string Class, Subject,strclassno, strSubNo, strChpNo;
//             int classNo, subjectNo, Chapter, chapterNo, questionNo;
//             cout<<"====Classes===="<<endl;
//             tree.DisplayClasses();
//             int size = tree.GetClassSize();
//             cout<<"Choose the class: ";
//             cin>>strclassno;
//             // exception
//                 if(!isInteger(strclassno)){
//                     cout<<"Invalid choice. Please enter valid input!"<<endl;
//                     continue;
//                 }
//                 classNo = stringToint(strclassno);
//             // exception end
//             if(classNo < 0 || classNo > size){
//                 cout<<"Invalid input, Class not found"<<endl;
//             }
//             else{
//                 Class = tree.Getclass(classNo);
//                 cout<<"====Subjects===="<<endl;
//                 tree.DisplaySubjects(Class);
//                 int subsize = tree.GetSubjectsSize(Class);
//                 cout<<"Choose the subject: ";
//                 cin>>strSubNo;
//                 // exception
//                     if(!isInteger(strSubNo)){
//                         cout<<"Invalid choice. Please enter valid input!"<<endl;
//                         continue;
//                     }
//                     subjectNo = stringToint(strSubNo);
//                 // exception end
//                 if(subjectNo < 0 || subjectNo > subsize){
//                     cout<<"Invalid input, Subject not found"<<endl;
//                 }
//                 else{
//                     Subject = tree.GetSubject(Class,subjectNo);
//                     cout<<"====Chapters===="<<endl;
//                     tree.DisplayChapters(Class,Subject);
//                     int chpsize = tree.GetChaptersSize(Class,Subject);
//                     cout<<"Choose the chapter: ";
//                     cin>>strChpNo;
//                     // exception
//                         if(!isInteger(strChpNo)){
//                             cout<<"Invalid choice. Please enter valid input!"<<endl;
//                             continue;
//                         }
//                         chapterNo = stringToint(strChpNo);
//                     // exception end
//                     if( chapterNo < 0 || chapterNo > chpsize){
//                         cout<<"Invalid input, Chapter not found"<<endl;
//                     }
//                     else{
//                         Chapter = tree.GetChaptersNo(Class,Subject,chapterNo);
//                         cout<<"====QUESTIONS===="<<endl;
//                         tree.DisplayQuestions(Class,Subject,Chapter);
//                         cout<<"Enter the Question No to delete : ";
//                         cin>>questionNo;
//                         if(!tree.FindQuestion(Class,Subject,Chapter,questionNo)){
//                             cout<<"This Question does not exist!"<<endl;
//                         }
//                         else{
//                             tree.DeleteQuestion(Class, Subject, Chapter, questionNo);
//                             cout<<"The Question has been deleted successfully!"<<endl;
//                             tree.DisplayQuestions(Class,Subject,Chapter);
//                         }
//                     }
//                 }
//             }
//         }
//         else if(dummychoice == 9){
//         //Exit
//             break;
//         }
//         else{
//             cout<<"Invalid choice. Please enter the valid input."<<endl;
//         }
//         tree.saveEntireTree();
//         //tree.DisplayEntireTree();
//     }
// }
// //----------------------------------------------------END-------------------------------------------------------//



// //----------------------------------------------Main Implementation---------------------------------------------//
// int main(){
// NAryTree tree = NAryTree("SchoolName", "the address", "themail@gmail.com");
// tree.loadEntireTree();
// while(true){
//     int user;
//     string struser;
//     cout<<"Welcome to the Official Dashboard!"<<endl;
//     cout<<"Select"<<endl;
//     cout<<"1. Admin"<<endl;
//     cout<<"2. Student"<<endl;
//     cout<<"3. Exit"<<endl;
//     cout<<"Enter your access: ";
//     cin>>struser;
//     //exception
//         if(!isInteger(struser)){
//             cout<<"Invalid choice. Please enter valid input!"<<endl;
//             continue;
//         }
//         user = stringToint(struser);
//     //exception end
//     if( user == 1){
//         UserType = "Admin";
//         AdminAccess(tree);
//     }
//     else if( user == 2){
//         UserType = "STD";
//         StudentAccess(tree);
//     }
//     else if( user == 3){
//         cout<<"GoodBye"<<endl;
//         break;
//     }
//     else{
//         cout<<"Invalid choice. Please enter the correct choice."<<endl;
//     }
// }
// return 0;
// }
