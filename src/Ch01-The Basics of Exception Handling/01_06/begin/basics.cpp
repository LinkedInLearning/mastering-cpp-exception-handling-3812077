#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const string readConfigFile(const string &filename)
{
    try {
        ifstream file(filename);
        string line;
        string text;
        while (getline(file, line))
        {
            text += line;
            text += '\n';
        }
        return text;
    } catch (const std::exception &e) {
        std::cout << "Exception occurred " << e.what() << std::endl;
    }
   return "";
}

int main()
{
    cout << "Reading configuration:" << endl;
    try
    {
        string text = readConfigFile("configuration.txt");
        cout << text;
    }
    catch (const std::exception &e)
    {
        std::cout << "Exception occurred " << e.what() << std::endl;
    }

    return 0;
}
