#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// 用户结构体
struct User {
    string username;
    string password;
};

// 函数声明
void displayMenu();
void registerUser();
bool loginUser();
bool userExists(const string& username);
void saveUser(const User& user);
vector<User> loadUsers();
string toLower(const string& str);

int main() {
    int choice;
    bool running = true;

    while (running) {
        displayMenu();
        cout << "请输入您的选择: ";
        cin >> choice;
        cin.ignore(); // 清除输入缓冲区

        switch (choice) {
        case 1:
            registerUser();
            break;
        case 2:
            if (loginUser()) {
                cout << "登录成功! 欢迎回来!\n";
                system("\"F:\\project3\\x64\\Debug\\project3.exe\"");
                running = false;  // 登录成功后设置running为false，退出循环
            }
            else {
                cout << "登录失败! 用户名或密码错误!\n";
            }
            break;
        case 3:
            running = false;
            cout << "感谢使用三体登录系统，再见!\n";
            break;
        default:
            cout << "无效的选择，请重新输入!\n";
        }
    }

    return 0;
}

// 显示菜单
void displayMenu() {
    cout << "\n===== 三体登录系统 =====\n";
    cout << "1. 注册\n";
    cout << "2. 登录\n";
    cout << "3. 退出\n";
    cout << "========================\n";
}

// 注册新用户
void registerUser() {
    User newUser;

    cout << "\n===== 用户注册 =====\n";
    cout << "请输入用户名: ";
    getline(cin, newUser.username);

    // 检查用户名是否已存在
    if (userExists(newUser.username)) {
        cout << "该用户名已被使用，请选择其他用户名!\n";
        return;
    }

    cout << "请输入密码: ";
    getline(cin, newUser.password);

    // 简单的密码长度检查
    if (newUser.password.length() < 6) {
        cout << "密码长度至少需要6个字符!\n";
        return;
    }

    saveUser(newUser);
    cout << "注册成功! 您现在可以登录了。\n";
}

// 用户登录
bool loginUser() {
    string username, password;

    cout << "\n===== 用户登录 =====\n";
    cout << "请输入用户名: ";
    getline(cin, username);
    cout << "请输入密码: ";
    getline(cin, password);

    vector<User> users = loadUsers();
    string lowerUsername = toLower(username);

    for (const User& user : users) {
        if (toLower(user.username) == lowerUsername && user.password == password) {
            return true;
        }
    }

    return false;
}

// 检查用户名是否存在
bool userExists(const string& username) {
    vector<User> users = loadUsers();
    string lowerUsername = toLower(username);

    for (const User& user : users) {
        if (toLower(user.username) == lowerUsername) {
            return true;
        }
    }

    return false;
}

// 保存用户到文件
void saveUser(const User& user) {
    ofstream outFile("三体登录.txt", ios::app); // 追加模式

    if (outFile.is_open()) {
        outFile << user.username << " " << user.password << "\n";
        outFile.close();
    }
    else {
        cerr << "无法打开文件保存用户数据!\n";
    }
}

// 从文件加载所有用户
vector<User> loadUsers() {
    vector<User> users;
    ifstream inFile("三体登录.txt");

    if (inFile.is_open()) {
        User user;
        while (inFile >> user.username >> user.password) {
            users.push_back(user);
        }
        inFile.close();
    }

    return users;
}

// 将字符串转换为小写
string toLower(const string& str) {
    string lowerStr = str;
    transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(),
        [](unsigned char c) { return tolower(c); });
    return lowerStr;
}