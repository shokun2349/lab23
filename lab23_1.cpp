#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<cstdlib>

using namespace std;

char score2grade(int score){
    if(score >= 80) return 'A';
    if(score >= 70) return 'B';
    if(score >= 60) return 'C';
    if(score >= 50) return 'D';
    else return 'F';
}

string toUpperStr(string x){
    string y = x;
    for(unsigned i = 0; i < x.size();i++) y[i] = toupper(x[i]);
    return y;
}

void importDataFromFile(string filename, vector<string> &names, vector<int> &scores, vector<char> &grades){
    ifstream source(filename);
    string textline;
    while(getline(source, textline)){
        char name[100];
        int a, b, c;
        // ใช้ sscanf เพื่อแยกชื่อ (ถึงตัว :) และคะแนน 3 ตัว
        sscanf(textline.c_str(), "%[^:]: %d %d %d", name, &a, &b, &c);
        
        names.push_back(name);
        
        int sum = a + b + c;
        scores.push_back(sum);
        grades.push_back(score2grade(sum));
    }

}

void getCommand(string &command, string &key){
    cout << "Please input your command: \n";
    cin >> command; // รับคำสั่งแรก (เช่น name, grade, exit)
    
    string temp;
    getline(cin, temp); // รับข้อความที่เหลือในบรรทัดนั้นเป็น key
    
    // ตัดช่องว่างด้านหน้าของ key ออก โดยเปลี่ยนชนิดตัวแปรเป็น size_t
    size_t loc = temp.find_first_not_of(" \t"); 
    if(loc != string::npos){
        key = temp.substr(loc);
    }else{
        key = "";
    }
}

void searchName(vector<string> &names, vector<int> &scores, vector<char> &grades, string key){
    bool found = false;
    cout << "---------------------------------\n";
    for(size_t i = 0; i < names.size(); i++){
        // เปรียบเทียบชื่อเป็นตัวพิมพ์ใหญ่ทั้งหมด (case-insensitive)
        if(toUpperStr(names[i]) == key){
            cout << names[i] << "'s score = " << scores[i] << "\n";
            cout << names[i] << "'s grade = " << grades[i] << "\n";
            found = true;
        }
    }
    if(!found){
        cout << "Cannot found.\n";
    }
    cout << "---------------------------------\n";
}

void searchGrade(vector<string> &names, vector<int> &scores, vector<char> &grades, string key){
    bool found = false;
    cout << "---------------------------------\n";
    for(size_t i = 0; i < names.size(); i++){
        // ตรวจสอบว่าเกรดตรงกับ key ที่ป้อนมาหรือไม่
        if(key.length() == 1 && grades[i] == key[0]){
            cout << names[i] << " (" << scores[i] << ")\n";
            found = true;
        }
    }
    if(!found){
        cout << "Cannot found.\n";
    }
    cout << "---------------------------------\n";
}


int main(){
    string filename = "name_score.txt";
    vector<string> names;
    vector<int> scores;
    vector<char> grades; 
    importDataFromFile(filename, names, scores, grades);
    
    do{
        string command, key;
        getCommand(command,key);
        command = toUpperStr(command);
        key = toUpperStr(key);
        if(command == "EXIT") break;
        else if(command == "GRADE") searchGrade(names, scores, grades, key);
        else if(command == "NAME") searchName(names, scores, grades, key);
        else{
            cout << "---------------------------------\n";
            cout << "Invalid command.\n";
            cout << "---------------------------------\n";
        }
    }while(true);
    
    return 0;
}