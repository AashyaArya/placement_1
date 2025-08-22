#include <bits/stdc++.h>
using namespace std;
typedef long long cpp_int;

struct Rat {
 cpp_int num = 0, den = 1;
 Rat() {}
 Rat(cpp_int n): num(n), den(1) {}
 Rat(cpp_int n, cpp_int d) {
 if (d < 0) n = -n, d = -d;
 cpp_int g = gcd(abs(n), abs(d));
 num = n / g; den = d / g;
 }
 static cpp_int gcd(cpp_int a, cpp_int b) {
 while (b != 0) { cpp_int t = a % b; a = b; b = t; }
 return a < 0 ? -a : a;
 }
 static cpp_int abs(cpp_int a){ return a < 0 ? -a : a; }
};

Rat operator+(const Rat& a, const Rat& b){
 return Rat(a.num*b.den + b.num*a.den, a.den*b.den);
}
Rat operator-(const Rat& a, const Rat& b){
 return Rat(a.num*b.den - b.num*a.den, a.den*b.den);
}
Rat operator*(const Rat& a, const Rat& b){
 return Rat(a.num*b.num, a.den*b.den);
}
Rat operator/(const Rat& a, const Rat& b){
 return Rat(a.num*b.den, a.den*b.num);
}

// Convert digit character to value
int digitVal(char c){
 if ('0'<=c && c<='9') return c-'0';
 if ('a'<=c && c<='z') return 10 + (c-'a');
 if ('A'<=c && c<='Z') return 10 + (c-'A');
 return -1;
}

// Decode number from given base to decimal
cpp_int decodeBase(const string& s, int base){
 cpp_int result = 0;
 for(char c : s){
 int digit = digitVal(c);
 if (digit < 0 || digit >= base) {
 cout << "Invalid digit: " << c << endl;
 return -1;
 }
 result = result * base + digit;
 }
 return result;
}

// Lagrange interpolation to find secret (constant term)
Rat findSecret(const vector<pair<cpp_int, cpp_int>>& points){
 Rat secret(0);
 int k = points.size();
 
 for(int i = 0; i < k; i++){
 cpp_int xi = points[i].first;
 cpp_int yi = points[i].second;
 
 // Calculate Lagrange basis polynomial Li(0)
 Rat Li(1);
 for(int j = 0; j < k; j++){
 if (i != j) {
 cpp_int xj = points[j].first;
 // Li(0) = product of (-xj)/(xi-xj) for all j != i
 Li = Li * Rat(-xj, xi - xj);
 }
 }
 
 // Add yi * Li(0) to secret
 secret = secret + (Rat(yi) * Li);
 }
 
 return secret;
}

int main(){
 // Test Case 1
 cout << "=== TEST CASE 1 ===" << endl;
 
 // Manual input for test case 1
 vector<pair<cpp_int, cpp_int>> points1;
 
 // Point 1: x=1, base=10, value="4" -> y=4
 points1.push_back({1, decodeBase("4", 10)});
 
 // Point 2: x=2, base=2, value="111" -> y=7
 points1.push_back({2, decodeBase("111", 2)});
 
 // Point 3: x=3, base=10, value="12" -> y=12
 points1.push_back({3, decodeBase("12", 10)});
 
 // Point 6: x=6, base=4, value="213" -> y=39
 points1.push_back({6, decodeBase("213", 4)});
 
 cout << "Decoded points:" << endl;
 for(auto p : points1) {
 cout << "(" << p.first << ", " << p.second << ")" << endl;
 }
 
 // Use first k=3 points
 vector<pair<cpp_int, cpp_int>> selected1(points1.begin(), points1.begin() + 3);
 
 Rat secret1 = findSecret(selected1);
 cout << "Secret for Test Case 1: " << secret1.num << endl;
 cout << endl;
 
 // Test Case 2
 cout << "=== TEST CASE 2 ===" << endl;
 
 vector<pair<cpp_int, cpp_int>> points2;
 
 // Manually decode all points from test case 2
 points2.push_back({1, decodeBase("13444211440455345511", 6)});
 points2.push_back({2, decodeBase("aed7015a346d63", 15)});
 points2.push_back({3, decodeBase("6aeeb69631c227c", 15)});
 points2.push_back({4, decodeBase("e1b5e05623d881f", 16)});
 points2.push_back({5, decodeBase("316034514573652620673", 8)});
 points2.push_back({6, decodeBase("2122212201122002221120200210011020220200", 3)});
 points2.push_back({7, decodeBase("20120221122211000100210021102001201112121", 3)});
 
 cout << "Decoded points (first 7):" << endl;
 for(int i = 0; i < min(7, (int)points2.size()); i++) {
 cout << "(" << points2[i].first << ", " << points2[i].second << ")" << endl;
 }
 
 // Use first k=7 points
 vector<pair<cpp_int, cpp_int>> selected2(points2.begin(), points2.begin() + 7);
 
 Rat secret2 = findSecret(selected2);
 cout << "Secret for Test Case 2: " << secret2.num << endl;
 
 return 0;
}