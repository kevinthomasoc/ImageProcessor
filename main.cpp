#include <iostream>
#include <fstream>
#include <string>
#include <vector>


using namespace std;

string getPPMFlavor(const string& filename){
    ifstream file(filename, ios::binary);

    if (!file.is_open()){
        return "Error: Could not open file";
    }

    string firstValues;
    file >> firstValues;

    return firstValues;

}

void grayscale(const string& inputFilename, const string& outputFilename){
    // Open the file
    ifstream inFile(inputFilename, ios::binary);
    if (!inFile){
        cerr << "Error: Could not open file" << endl;
        return;
    }

    // Parse Header
    string format;
    int width, height, maxColor;

    inFile >> format >> width >> height >> maxColor;

    if (format != "P6"){
        cerr << "Error: This only supports P6 format" << endl;
        return;
    }

    inFile.ignore(1);
    long vectorSize = width * height * 3;
    vector<unsigned char> pixelData(vectorSize);

    inFile.read(reinterpret_cast<char*> (pixelData.data()), vectorSize);

    for (int i = 0; i < vectorSize; i += 3){

        unsigned char r = pixelData[i];
        unsigned char g = pixelData[i+1];
        unsigned char b = pixelData[i+2];

        unsigned char gray = (unsigned char)(0.299 * r + 0.587 * g + 0.114 * b);
        
        pixelData[i] = gray;
        pixelData[i+1] = gray;
        pixelData[i+2] = gray;
        
    }
    ofstream outFile(outputFilename, ios::binary);
    if (!outFile.is_open()){
        cerr << "Error: could not open output file." << endl;
        return;
    }
    

    outFile << "P6\n" << width << " " << height << "\n" << maxColor << "\n";
    outFile.write(reinterpret_cast<const char*>(pixelData.data()), vectorSize);
    outFile.close();
    cout << "File: " << inputFilename << " has been grayscaled." << endl;

}

int main(){
    string PPMImageFlavor = getPPMFlavor("../../testimage.ppm");
    cout << PPMImageFlavor << endl;

    grayscale("../../testimage.ppm", "../../gray_output.ppm");
    
    return 0;
}
