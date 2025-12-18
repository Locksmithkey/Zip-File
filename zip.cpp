#include <iostream>
#include <fstream>
#include <string>
#include "huffman.h"

string extract(int[], ifstream&);

int main(int argc, char* argv[])
{
	HuffmanTree HT;
	double compression;
	int chr[256];
	int sourceNum =  0;
	int fileBits = 0;

	string file = argv[argc - 1];

	ifstream inFile(file);
	
	if(inFile.is_open())
	{
		//Extracts data from input file for further manipulation of data
		string line = extract(chr, inFile);
		
		//Insert characters and weights into huffman tree and counts
		//how many unique characters are in the file.
		for(char ch = char(0); ch <= char(126); ch++)
		{
			if(chr[ch] > 0)
			{
				HT.insert(ch, chr[ch]);
				sourceNum += chr[ch];
			}
		}
		
		//Creates and adds number of characters from input to header of output file.	
		ofstream outFile(file += ".zip");
		outFile << HT.numNodes() << "\n";
		
		HT.build();

		//Writes to the output file the ASCII and huffman code of each unique character.
		for(char ch = char(0); ch <= char(126); ch++)
		{
			if(chr[ch] > 0)
				outFile << to_string(int(ch)) << " " << HT.GetCode(ch) << "\n";
		}

		//Prints encoded string of data into the output file.
		//Also records the amount of bits used to create encoded string.
		for(int i = 0; i < line.length(); i++)
		{
			outFile << HT.GetCode(line[i]);
			fileBits += HT.GetCode(line[i]).length();
		}
		
		outFile.close();	
	}
	else
		cout << file << " doesn't exit." << endl;

	//Performs different options based on  command line arguments 
	if(argc == 3)
	{
		string command = argv[1];

		if(command == "--t")	//Print huffman table with all associated attributes
			HT.PrintTable();

		if(command == "--help")
		{
			cout << "\nUsage: ZIP [OPTION]... [FILE]..." << endl;
			cout << "Compress a text file using Huffman encoding.\n" << endl;
			cout << " --t\t Displaye the Huffman encoding table." << endl;
			cout << " --help\t Provide help on command.\n" << endl;
		}
	}

	if(argc == 2)
	{
		//Calculates compression rate of input to output file after encoding.
		compression = 1 - ((double)fileBits / (sourceNum * 8));
		cout.precision(4);
		cout << "\nFile Successfully Compressed To " << fileBits;
		cout << " Bits. (" << (compression * 100.0) << "% Less).\n" << endl; 
	}	
}

//Function reads amount of reoccurances of each character in input file.
string extract(int Letters[], ifstream& file) 
{
	char ch;
	string line;

	for (char ch = char(0);  ch <= char(126);  ch++)
		Letters[ch] = 0;

	while (file.get(ch))
	{
		Letters[ch] += 1;
		line += ch;
	}
	
	file.close();
	
	return line;
}


