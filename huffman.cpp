#include "huffman.h"
#include <iostream>
using namespace std;

//Class contructor
HuffmanTree:: HuffmanTree()
	: numChars(0), built(false) {}

void HuffmanTree:: insert(char ch, int weight) //Adds character and associated weight to vector
{
    HNode newNode = {ch, weight, -1, -1}; 
    built = false;
    nodes.push_back(newNode);
    numChars++;

}

bool HuffmanTree:: inTree(char ch) //Determines if vector contains passed in character
{
	if(lookUp(ch) > -1)
		return true;
	else
		return false;
}

int HuffmanTree:: GetFrequency(char ch) //Public GetFrequency method
{
	return GetFrequency(lookUp(ch));
}

int HuffmanTree:: GetFrequency(int i) //Returns the number of time a single charater occurs`
{
	return nodes[i].weight;
}

int HuffmanTree:: lookUp(char ch) //Returns index of passed in character 
{
	for(int i = 0; i < nodes.size(); i++)
	{
		if(nodes[i].ch == ch)
			return i;
	} 	
	
	return -1;
}

string HuffmanTree:: GetCode(char ch) //Returns encoded bit string of passed in characters
{
	return GetCode(lookUp(ch));
}


string HuffmanTree:: GetCode(int i) //Private method for public GetCode method.
{
	if(!built)
	{
		cout << "Tree not built. " << endl;
		return "";
	}

	if(nodes[i].parent == -1)
		return "";
	else
		return (GetCode(nodes[i].parent) + (char)(nodes[i].childType + '0'));
}

void HuffmanTree:: PrintTable() //Rpints Charatcers along with its attributes
{
	int count = 1;
	int origNum = (numChars + 1) / 2;

        cout << "\n+++++++++++ ENCODING TABLE +++++++++++\n\n";
	cout << "Index\tChar\tWeight\tParent\tChildType" << endl;
	
	for(int i = 0; i < numChars; i++)
	{
		cout << i  << "\t";
		if(nodes[i].ch == 'T' && i >= origNum)
		{
			cout << nodes[i].ch << count << "\t";
			count++;
		}

		//Handles if character is space or new line	
		else if(nodes[i].ch == ' ')
			cout << "sp\t";
		else if(nodes[i].ch == '\n')
			cout << "\\n\t";
		else
			cout << nodes[i].ch << "\t";

		//Prints weight of each node.
		cout << nodes[i].weight << "\t";

		//Handles normal and root table printing of parent and child type.
		if(nodes[i].parent == -1)
			cout << "N/A\t";
		else
			cout << nodes[i].parent << "\t";

		if(nodes[i].childType == -1)
			cout << "N/A\t";
		else 
			cout << nodes[i].childType << endl; 
	}

	cout << "\n";
}

int HuffmanTree:: numNodes() //Returns current number of nodes in vector
{
	return numChars;
}	

void HuffmanTree:: build() //Merges the two current smallest nodes in vector and assigned child type to build table
{	

	int min1, min2, nodeWeight;
	int num = numChars;
	
	if(numChars == 0)
	{
		cout << "Empty Tree" << endl;
		return;
	}

	for(int i = 0; i < num - 1; i++)
	{
		min1 = minWeight();
		min2 = minWeight();

		nodeWeight = nodes[min1].weight + nodes[min2].weight;

		insert('T', nodeWeight);
		
		nodes[min1].childType = 0;
		nodes[min2].childType = 1;
	} 

	built = true;
}

int HuffmanTree:: minWeight() // Returns the index of the element with the smallest weight
{
	int minIndex = -1;
	int num = numChars;

	for(int i = 0; i < num; i++)
	{	
		if(nodes[i].parent == -1)
		{
			if(minIndex == -1 || nodes[i].weight < nodes[minIndex].weight)
				minIndex = i;	
		}
	}

	if(minIndex != -1)
		nodes[minIndex].parent = num; //Updates the parent when minimum node is found
		
	return minIndex; 
}	



