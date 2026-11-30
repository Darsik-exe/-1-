#include <iostream>
#include <string>
#include "stack.h"
#include "queue.h"

struct node {
    std::string s;
    int type;

    node() {
        s.clear();
        type = -1;
    }

    node(const std::string& s) {
        this -> s = s;
        type = -1;
    }

    node(const std::string& s, const int& type) {
        this -> s = s;
        this -> type = type;
    }
};

bool isOperation(const char& x);
bool isNumber(const char& x);
bool isCorrectSymbol(const char& x);
int getPriority(const char& c);
int toInt(const std::string& s);

int main() {
    std::cout << "Write:\n";
    
    std::string s;
    getline(std::cin, s);

    while (s.find(" ") != -1) {
        s.erase(s.find(" "), 1);
    }

    int n = s.size();

    for (int i = n - 2; i >= 0; --i) {
        if (isNumber(s[i]) && s[i + 1] == '(') s.insert(i + 1, "*");
        if (s[i] == ')' && s[i + 1] == '(') s.insert(i + 1, "*");
    }

    n = s.size();

    { //check is expression correct

    if (n == 0) {
        std::cout << "WTF1???";
        
        return 0;
    }

    int cnt = 0;
    for (const auto& to : s) {
        if (to == '(') 
            ++cnt;
        if (to == ')') 
            --cnt;

        if (cnt < 0) {
            std::cout << "WTF2???";

            return 0;
        }
    } 

    if (cnt != 0) {
        std::cout << "WTF3???";

        return 0;
    }
    
    for (int i = 0; i < n - 1; ++i) {
        if (s[i] == '(' && s[i + 1] == ')') {
            std::cout << "WTF4???";

            return 0;
        }
    }

    for (const auto& to : s) {
        if (!isCorrectSymbol(to)) {
            std::cout << "WTF5???";

            return 0;
        }
    }

    for (int i = 0; i < n - 1; ++i) {
        if (s[i + 1] == '-' && isOperation(s[i])) 
            continue;
        if (isOperation(s[i]) && !(isNumber(s[i + 1]) || s[i + 1] == '(')) {
            std::cout << "WTF6???";

            return 0;
        }
    }

    if (isOperation(s[n - 1])) {
        std::cout << "WTF7???";

        return 0;
    }

    if (s[0] == '*' || s[0] == '/') {
        std::cout << "WTF8???";

        return 0;
    }

    for (int i = 1; i < n - 1; ++i) {
        if (s[i] == '/' || s[i] == '*') {
            if (!(isNumber(s[i - 1]) || s[i - 1] == ')') || !(isNumber(s[i + 1]) || s[i + 1] == '(' || s[i + 1] == '-')) {
                //std::cout << ">>>> " <<  << '\n';
                std::cout << "WTF9???";

                return 0;
            }
        }
    }

    } // end of check
    
    queue<node> cs;
    
    { //to polish
        
    stack< std::pair<long double, std::string> > st;
        
    std::string number;
    
    for (int i = 0; i < n; ++i) {
        if (isNumber(s[i])) {
            number += s[i];
            
            continue;
        }
        
        if (!number.empty()) {
            cs.push(node(number));
            number.clear();
        }
        
        if (s[i] == ')') {
            while (st.top().first) {
                cs.push(node(st.top().second, st.top().first));
                st.pop();
            }
            st.pop();
            
            continue;
        }

        std::pair <long double, std::string> x;

        if (s[i] == '(') {
            x.first = 0;
            x.second = s[i]; 
            st.push(x);

            continue;
        }
        if (s[i] == '-' && (i == 0 || (!isNumber(s[i - 1]) && s[i - 1] != ')'))) {
            x.first = 4;
            x.second = s[i];
        }
        else {
            x.first = getPriority(s[i]);
            x.second = s[i];
        }

        while (!st.empty() && (st.top().first > x.first || (x.first <= 2 && st.top().first == x.first))) {
            cs.push(node(st.top().second, st.top().first));
            st.pop();
        }

        st.push(x);
    }
    
    if (!number.empty()) cs.push(number);
    
    while (!st.empty()) {
        cs.push(node(st.top().second, st.top().first));
        st.pop();
    }
    
    } // end of block
    
    stack<long double> ans;

    { //get answer

    while (!cs.empty()) {
        const auto& to = cs.front();
        cs.pop();

        if (to.type == -1) {
            ans.push(toInt(to.s));
            
            continue;
        }
        
        if (to.type == 4) {
            int x = ans.top();
            ans.pop();
            ans.push(-x);
        
            continue;
        }

        long double x = ans.top();
        ans.pop();

        long double y = ans.top();
        ans.pop();

        if (to.s == "/") 
            y /= x;
        
        if (to.s == "*") 
            y *= x;
         
        if (to.s == "+") 
            y += x;
    
        if (to.s == "-") 
            y -= x;

        ans.push(y);
    }


    } //end of block

    std::cout << ans.top();

    return 0;
}

bool isOperation(const char& x) {
    if (x == '+' || x == '-' || x == '*' || x == '/') 
        return true;
    else 
        return false;
}

bool isNumber(const char& x) {
    if (x >= '0' && x <= '9') 
        return true;
    else 
        return false;
}

bool isCorrectSymbol(const char& x) {
    if (x == '(' || x == ')') 
        return true;
    if (isNumber(x)) 
        return true;
    if (isOperation(x)) 
        return true;
    
    return false;
}

int getPriority(const char& c) {
    if (c == '-' || c == '+') return 1;
    if (c == '*' || c == '/') return 2;

    return 3;
}

int toInt (const std::string& s) {
    int x = 0;
    for (int i = 0; i < s.size(); ++i) 
        x = x * 10 + s[i] - '0';

    return x;
}
