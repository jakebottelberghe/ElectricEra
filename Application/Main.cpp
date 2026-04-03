#include "Main.hpp"

using DataModel::PowerLogFile;
using DataModel::ParseFileResponse;

using std::cout;
using std::cerr;
using std::string_view;

int main( int argc, char** argv )
{
	if ( argc != 2)
	{
		cout << "ERROR";
		cerr << "Please only pass the file path only.";
		return -1;
	}
	
	PowerLogFile logFile;
	string_view filePath = string_view(argv[1]);
	ParseFileResponse response = logFile.ParseFile(filePath);
	switch(response)
	{
		case ParseFileResponse::Ok:
			logFile.WritePowerStationPercent(cout);
		break;
		case ParseFileResponse::Error_File_Does_Not_Exists :
			cout << "ERROR";
			cerr << "File: " << argv[1] << ", does not exists.";
		break;
		case ParseFileResponse::Error_Incorrect_Input:
			cout << "ERROR";
			cerr << "No file was passed in.";
		break;
		case ParseFileResponse::Error_Parsing:
			cout << "ERROR";
			cerr << "Data was in the correct format.";
		break;
		case ParseFileResponse::Error_PowerStation_In_Use:
			cout << "ERROR";
			cerr << "Power station id where reused.";
		break;
	}
	return (int)(response);
}
