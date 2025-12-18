#include <iostream>
#include <map>
#include <fstream>
#include <string>

using namespace std;


int main (int argc, char* argv[])
{
	map<string, char> unzip;
	string HCode, encoded, line, zip, code, outFile;
	int numChars, ascii;

	string file = argv[1];
	
	ifstream zipFile(file);		
	
	if(zipFile.is_open() && file.find(".zip") != string::npos)
	{
		getline(zipFile, line);
		numChars = stoi(line);

		for(int i = 0; i < numChars; i++)
		{
			getline(zipFile, encoded);
		
			ascii = stoi(encoded.substr(0, encoded.find(" ")));
			HCode = encoded.substr(encoded.find(" ") + 1);
		
			unzip[HCode] = char(ascii);
		}

		getline(zipFile, zip);
		zipFile.close();

		outFile = file.substr(0, file.find('.'));
		ofstream unzippedFile(outFile);

		for(int i = 0; i < zip.length(); i++)
		{
			code += zip[i];
		
			if(unzip.find(code) != unzip.end())
			{
				unzippedFile.put(unzip[code]);
				code = "";				
			}
		}
	
		unzippedFile.close();
		cout << "File Successfully Inflated Back To Original.." << endl;
	}
	else
		cout << "ZIP File Doesn't Exist" << endl;

	return 0;
}
