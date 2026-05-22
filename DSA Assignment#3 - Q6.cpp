#include<iostream>
#include<stack>
using namespace std;

int evaluatePostfix(string expr){
    stack<int> s;
    
    for(int i = 0; i < expr.length(); i++){
        char ch = expr[i];
        
        if(isdigit(ch)){
            s.push(ch - '0');
        }
        else if(ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            if (s.size() < 2) {
                cout << "Error: Invalid Postfix Expression Structure" << endl;
                return -1;
            }

            int val2 = s.top();
            s.pop();
            int val1 = s.top();
            s.pop();
            
            switch(ch){
                case '+':
                    s.push(val1 + val2);
                    break;
                case '-':
                    s.push(val1 - val2);
                    break;
                case '*':
                    s.push(val1 * val2);
                    break;
                case '/':
                    if(val2 == 0){
                        cout << "Division by zero not allowed" << endl;
                        return -1;
                    }
                    s.push(val1 / val2);
                    break;
            }
        }
    }
    
    if(s.empty()) return -1;
    return s.top();
}

int main(){
    cout << "===== Q6: POSTFIX EVALUATION TEST =====" << endl;
    
    cout << "Result of \"23+\": " << evaluatePostfix("23+") << endl;
    cout << "Result of \"53*2+\": " << evaluatePostfix("53*2+") << endl;
    cout << "Result of \"842/*\": " << evaluatePostfix("842/*") << endl;
    
    cout << "\nTesting Division by Zero Case:" << endl;
    cout << "Result of \"40/\": " << evaluatePostfix("40/") << endl;
    
    return 0;
}
