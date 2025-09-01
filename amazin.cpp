#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include <sstream>
#include <map>
#include <algorithm>

using namespace std;

struct Point {
    long double x;
    long double y;
    
    // Add comparison operator for sorting
    bool operator<(const Point& other) const {
        return x < other.x;
    }
};

// Convert from any base to decimal
long long convertToDecimal(const string& value, int base) {
    long double result = 0;
    long double power = 1;
    
    for (int i = value.length() - 1; i >= 0; i--) {
        char digit = value[i];
        int digitValue;
        
        if (digit >= '0' && digit <= '9') {
            digitValue = digit - '0';
        } else if (digit >= 'a' && digit <= 'z') {
            digitValue = digit - 'a' + 10;
        } else if (digit >= 'A' && digit <= 'Z') {
            digitValue = digit - 'A' + 10;
        } else {
            continue;
        }
        
        if (digitValue >= base) {
            cerr << "Invalid digit for base!" << endl;
            return -1;
        }
        
        result += digitValue * power;
        power *= base;
    }
    
    return result;
}

// Lagrange interpolation to find constant term (evaluate at x=0)
long double findConstantTerm(vector<Point>& points, int k) {
    long double constant = 0.0;
    
    for (int i = 0; i < k; i++) {
        long double term = points[i].y;
        
        // Calculate Lagrange basis polynomial L_i(0)
        for (int j = 0; j < k; j++) {
            if (i != j) {
                term *= (0.0 - points[j].x) / (double)(points[i].x - points[j].x);
            }
        }
        
        constant += term;
    }
    
    return constant;
}

// Simple JSON parser for our specific format
void parseJSON(const string& filename, int& n, int& k, vector<Point>& points) {
    ifstream file(filename);
    string line;
    
    map<int, pair<int, string>> data; // x -> (base, value)
    
    while (getline(file, line)) {
        // Look for n and k
        if (line.find("\"n\":") != string::npos) {
            size_t pos = line.find(":");
            string num = "";
            for (size_t i = pos + 1; i < line.length(); i++) {
                if (isdigit(line[i])) num += line[i];
                else if (!num.empty()) break;
            }
            n = stoi(num);
        }
        
        if (line.find("\"k\":") != string::npos) {
            size_t pos = line.find(":");
            string num = "";
            for (size_t i = pos + 1; i < line.length(); i++) {
                if (isdigit(line[i])) num += line[i];
                else if (!num.empty()) break;
            }
            k = stoi(num);
        }
        
        // Look for point data (e.g., "1": {)
        size_t quote1 = line.find("\"");
        if (quote1 != string::npos) {
            size_t quote2 = line.find("\"", quote1 + 1);
            if (quote2 != string::npos) {
                string key = line.substr(quote1 + 1, quote2 - quote1 - 1);
                
                // Check if it's a number (point x-coordinate)
                if (!key.empty() && isdigit(key[0]) && key != "n" && key != "k") {
                    int x = stoi(key);
                    int base = -1;
                    string value = "";
                    
                    // Read next few lines to get base and value
                    for (int i = 0; i < 5 && getline(file, line); i++) {
                        if (line.find("\"base\":") != string::npos) {
                            size_t pos = line.find(":");
                            string num = "";
                            for (size_t j = pos + 1; j < line.length(); j++) {
                                if (isdigit(line[j])) num += line[j];
                                else if (!num.empty()) break;
                            }
                            if (!num.empty()) base = stoi(num);
                        }
                        
                        if (line.find("\"value\":") != string::npos) {
                            size_t start = line.find("\"", line.find(":")) + 1;
                            size_t end = line.find("\"", start);
                            if (start != string::npos && end != string::npos) {
                                value = line.substr(start, end - start);
                            }
                        }
                        
                        if (line.find("}") != string::npos && base != -1 && !value.empty()) {
                            data[x] = {base, value};
                            break;
                        }
                    }
                }
            }
        }
    }
    
    file.close();
    
    // Convert data to points
    for (map<int, pair<int, string>>::iterator it = data.begin(); it != data.end(); ++it) {
        int x = it->first;
        int base = it->second.first;
        string value = it->second.second;
        
        long long y = convertToDecimal(value, base);
        points.push_back({x, y});
        
        cout << "Point " << x << ": base=" << base 
             << ", encoded=" << value 
             << ", decoded=" << y << endl;
    }
}

int main(int argc, char* argv[]) {
    string filename = "input.json";
    if (argc > 1) {
        filename = argv[1];
    }
    
    int n, k;
    vector<Point> points;
    
    cout << "=== PARSING JSON ===" << endl;
    parseJSON(filename, n, k, points);
    
    cout << "\nNumber of points (n): " << n << endl;
    cout << "Minimum points needed (k): " << k << endl;
    cout << "Polynomial degree: " << k - 1 << endl;
    
    // Sort points by x
    sort(points.begin(), points.end());
    
    cout << "\n=== USING FIRST " << k << " POINTS ===" << endl;
    for (int i = 0; i < k && i < points.size(); i++) {
        cout << "(" << points[i].x << ", " << points[i].y << ")" << endl;
    }
    
    // Calculate constant term
    long double constant = findConstantTerm(points, k);
    long long final_constant = round(constant);
    
    cout << "\n=== RESULT ===" << endl;
    cout << "Constant term (c): " << final_constant << endl;
    
    return 0;
}