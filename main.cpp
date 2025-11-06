#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Helper: Check if a string is a valid double format
bool isValidDouble(const string& s) {
    int i = 0, n = s.length();
    if (n == 0) return false;

    // Optional sign
    if (s[i] == '+' || s[i] == '-') i++;
    if (i >= n) return false;

    bool hasDigitsBeforeDot = false, hasDot = false, hasDigitsAfterDot = false;

    while (i < n) {
        if (isdigit(s[i])) {
            if (!hasDot) hasDigitsBeforeDot = true;
            else hasDigitsAfterDot = true;
        } else if (s[i] == '.') {
            if (hasDot) return false; // multiple dots
            hasDot = true;
        } else {
            return false;
        }
        i++;
    }

    if (hasDot) return hasDigitsBeforeDot && hasDigitsAfterDot;
    return hasDigitsBeforeDot;
}

// Helper: Normalize string (remove leading zeros, split into integer/decimal parts)
void normalize(const string& s, string& intPart, string& decPart, bool& isNegative) {
    int i = 0;
    isNegative = false;
    if (s[i] == '+' || s[i] == '-') {
        isNegative = (s[i] == '-');
        i++;
    }

    string raw = s.substr(i);
    size_t dotPos = raw.find('.');
    if (dotPos == string::npos) {
        intPart = raw;
        decPart = "";
    } else {
        intPart = raw.substr(0, dotPos);
        decPart = raw.substr(dotPos + 1);
    }

    // Remove leading zeros
    intPart.erase(0, intPart.find_first_not_of('0'));
    if (intPart.empty()) intPart = "0";

    // Remove trailing zeros in decimal
    while (!decPart.empty() && decPart.back() == '0') decPart.pop_back();
}

// Helper: Add two normalized positive numbers
string addNormalized(const string& aInt, const string& aDec, const string& bInt, const string& bDec) {
    string resInt, resDec;
    int carry = 0;

    // Pad decimals
    int maxDecLen = max(aDec.length(), bDec.length());
    string aD = aDec + string(maxDecLen - aDec.length(), '0');
    string bD = bDec + string(maxDecLen - bDec.length(), '0');

    // Add decimals
    for (int i = maxDecLen - 1; i >= 0; i--) {
        int sum = (aD[i] - '0') + (bD[i] - '0') + carry;
        carry = sum / 10;
        resDec.push_back((sum % 10) + '0');
    }
    reverse(resDec.begin(), resDec.end());

    // Pad integers
    int maxIntLen = max(aInt.length(), bInt.length());
    string aI = string(maxIntLen - aInt.length(), '0') + aInt;
    string bI = string(maxIntLen - bInt.length(), '0') + bInt;

    // Add integers
    for (int i = maxIntLen - 1; i >= 0; i--) {
        int sum = (aI[i] - '0') + (bI[i] - '0') + carry;
        carry = sum / 10;
        resInt.push_back((sum % 10) + '0');
    }
    if (carry) resInt.push_back(carry + '0');
    reverse(resInt.begin(), resInt.end());

    return resDec.empty() ? resInt : resInt + "." + resDec;
}

int main() {
    string filename;
    cout << "Enter input filename: ";
    cin >> filename;

    ifstream infile(filename);
    if (!infile) {
        cerr << "Error opening file.\n";
        return 1;
    }

    string a, b;
    int lineNum = 1;
    while (infile >> a >> b) {
        cout << "Line " << lineNum++ << ": " << a << " + " << b << " = ";

        if (!isValidDouble(a) || !isValidDouble(b)) {
            cout << "Invalid input(s)\n";
            continue;
        }

        string aInt, aDec, bInt, bDec;
        bool aNeg, bNeg;
        normalize(a, aInt, aDec, aNeg);
        normalize(b, bInt, bDec, bNeg);

        if (aNeg || bNeg) {
            cout << "Negative numbers not supported in addition yet.\n";
            continue;
        }

        string result = addNormalized(aInt, aDec, bInt, bDec);
        cout << result << "\n";
    }

    infile.close();
    return 0;
}
