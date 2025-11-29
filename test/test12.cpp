#include <iostream>
#include <cstdint>
#include <cstring>
#include <type_traits>


using namespace std;

template <typename T>
void setBit(T& value, int bitIndex, int bitValue)
{
    uint64_t buffer = 0;
    memcpy(&buffer, &value, sizeof(T));
    if (bitValue == 1) {
        buffer |= (uint64_t(1) << bitIndex);
    } else {
        buffer &= ~(uint64_t(1) << bitIndex);
    }
    memcpy(&value, &buffer, sizeof(T));
    cout << "Value after bit modification: " << value << endl;
}

template <typename N>
N clearMantissa(N& x)
{
    if (std::is_same<N, double>::value) {
        uint64_t* p = reinterpret_cast<uint64_t*>(&x);
        *p &= 0xFFF0000000000000ULL;
        return x;
    }
    else if (std::is_same<N, float>::value) {
        uint32_t* p = reinterpret_cast<uint32_t*>(&x);
        *p &= 0xFF800000U;
        return x;
    }
    return x;
}
    
void showMemorySize() {
cout << "Part 1)" << endl;
cout << "Int:" << sizeof(int) << endl;
cout << "Short int:" << sizeof(short int) << endl;
cout << "Long int:" << sizeof(int64_t) << endl;
cout << "Float:" << sizeof(float) << endl;
cout << "Double:" << sizeof(double) << endl;
cout << "Long double:" << sizeof(long double) << endl;
cout << "Char:" << sizeof(char) << endl;
cout << "Bool:" << sizeof(bool) << endl;
}

void bitsForInt(){
    int a;
    while (true) {
        cout << "Enter an int: ";
        cin >> a;
        if (!cin.fail() and (!(cin.get() != '\n'))) break;
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input! Please enter an integer.\n";
    }

    for(int i = 31; i>=0; i--){
        cout << ((a>>i) & 1);
        if (i % 31 == 0 and i !=0)
            cout << " - Sign bit\n";
        if (i % 8 == 0 and i !=0)
            cout << " ";
        if (i == 0)
            cout << " - significant bits\n";
    }
    cout << "If u want to change some bit type 1, else type 0: ";
    int flag;
    cin >> flag;
    if (flag == 1){
        int bitIndex, bitValue;
        cout << "Enter bit index(0-31): ";
        cin >> bitIndex;
        cout << "Enter bit value(0-1): ";
        cin >> bitValue;
        setBit<int>(a, bitIndex, bitValue);
    }
    else {
        cout << "No changes made to the integer." << endl;
    }
}

void bitsForFloat(){
    float b;
    while (true) {
        cout << "Enter an float: ";
        cin >> b;
        if (!cin.fail() and (!(cin.get() != '\n'))) break;
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input! Please enter a float.\n";
    }

    uint32_t f_b;
    memcpy(&f_b, &b, sizeof(b));
    for(int i = 31; i>=0; i--){
        cout << ((f_b>>i)&1);
        if (i % 31 == 0 and i !=0)
            cout << " - Sign bit\n";
        if (i % 23 == 0 and i !=0)
            cout << " - exp\n";
        if (i == 0)
            cout << " - mantissa\n";
        if (i % 8 == 0 and i !=0 and i < 23)
            cout << " ";
    }
    cout << "If u want to change any bit type 1, else type 0: ";
    int flag;
    cin >> flag;
    if (flag == 1){
        int bitIndex, bitValue;
        cout << "Enter bit index(0-31): ";
        cin >> bitIndex;
        cout << "Enter bit value(0-1): ";
        cin >> bitValue;
        setBit<float>(b, bitIndex, bitValue);
    }
    else {
        cout << "No changes made to the float." << endl;
    }
}

void bitsForDoub(){
    double c;
    while (true) {
        cout << "Enter an double: ";
        cin >> c;
        if (!cin.fail() and (!(cin.get() != '\n'))) break;
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input! Please enter a double.\n";
    }

    uint64_t d_c;
    memcpy(&d_c, &c, sizeof(c));
    for(int i = 63; i>=0; i--){
        cout << ((d_c>>i)&1);
        if (i % 63 == 0 and i !=0)
            cout << " - Sign bit\n";
        if (i % 52 == 0 and i !=0)
            cout << " - exp\n";
        if (i == 0)
            cout << " - mantissa\n";
        if (i % 8 == 0 and i !=0 and i < 52)
            cout << " ";
    }
    cout << "If u want to change any bit type 1, else type 0: ";
    int flag;
    cin >> flag;
    if (flag == 1){
        int bitIndex, bitValue;
        cout << "Enter bit index(0-63): ";
        cin >> bitIndex;
        cout << "Enter bit value(0-1): ";
        cin >> bitValue;
        setBit<double>(c, bitIndex, bitValue);
    }
    else {
        cout << "No changes made to the double." << endl;
    }
}


int main(){
    showMemorySize();

    cout << "\nPart 2)\n";
    bitsForInt();

    cout << "\nPart 3)\n";
    bitsForFloat();

    cout << "\nPart 4)\n";
    bitsForDoub();
    
    cout << "\nPart 5)\n";
    cout << "Allready was realized in parts 2, 3, 4.\n";

    cout << "\nPart 6) ¹23\n";
    cout << "Clearing mantissa of float/double number.\n";
    int z = 1;
    while (z != 0){
    cout << "Do u want to test float or double? Type f/d: ";
    char choice;
    cin >> choice;
    if (cin.fail() or cin.get() != '\n'){
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input! Please enter 'f' or 'd'.\n";
        continue;
    }
    if (choice == 'd'){
        double num;
        cout << "Enter a double: ";
        cin >> num;
        cout << "Original double: " << num << endl;
        clearMantissa<double>(num);
        cout << "Double after clearing mantissa: " << num << endl;
        }
    else if (choice == 'f'){
        float num;
        cout << "Enter a float: ";
        cin >> num;
        cout << "Original float: " << num << endl;
        clearMantissa<float>(num);
        cout << "Float after clearing mantissa: " << num << endl;
    }
    else {
        cout << "Invalid choice." << endl;
        continue;
    }
    cout << "Do u want to continue? Type 1 for yes, 0 for no: ";
        cin >> z;
        if (z == 0){
            break;
        }
    }
    cout << "End of program.\n";
    return 0;   
}