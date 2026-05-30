#include <iostream>
#include <vector>
#include <algorithm>
#include <sstream>


struct Word{
    std::string value;
    int pos;
    int line;
};

void BringToLower(std::string* word){
    for (char &c : *word){
        c = std::tolower(static_cast<unsigned char>(c));
    }
}
// basic definition of building Z-function
std::vector<int> BuildZFunction(std::string s) {
    int n = s.size();
    std::vector<int> z(s.size(),0);
    int l = 0;
    int r = 0;
    for (int i =1;i<n;i++){
        if (i<=r){
            z[i] = std::min(z[i-l], r-i+1);
        }
        while (i+z[i] <n && s[z[i]] == s[i+z[i]]){
            z[i]++;
        }
        if (i + z[i] - 1 > r){
            l = i;
            r = i+z[i]-1;
        }

    }
    return z;
}


std::vector<int> BuildZ(std::vector<std::string>& s){
    int n = s.size();
    std::vector<int> z(n,0);
    int l =0;
    int r = 0;
    for (int i=1;i<n;i++){
        if (i<=r){
            z[i] = std::min(r-i+1,z[i-l]);
        }
        while (i+z[i] <n && s[z[i]]==s[i+z[i]]){
            z[i]++;
        }
        if (i+z[i]-1>r){
            l=i;
            r = i+z[i]-1;
        }
    }
    return z;
}



int main(){
    std::string patterLine;
    if (!std::getline(std::cin, patterLine)){
        return 0;
    }
    std::vector<std::string> pattern;
    std::stringstream ss_p(patterLine);
    std::string wordBuffer;
    while (ss_p >> wordBuffer){
        BringToLower(&wordBuffer);
        pattern.push_back(wordBuffer);
    }
    std::vector<Word> textData;
    std::vector<std::string> combinedWords = pattern;
    combinedWords.push_back("$SENTINEL$");
    std::string curLineText;
    int lineCounter = 1;
    while (getline(std::cin, curLineText)){
        std::stringstream ss_t(curLineText);
        int wordCounter = 1;
        std::string buf;
        while (ss_t >> buf){
            BringToLower(&buf);
            textData.push_back(Word{value: buf, pos:wordCounter, line: lineCounter});
            combinedWords.push_back(buf);
            wordCounter+=1;
        }
        lineCounter+=1;
    }
    std::vector<int> ZArray = BuildZ(combinedWords);
    size_t offset = pattern.size()+1;
    for (size_t i = offset;i<ZArray.size();i++){
        if (ZArray[i] == pattern.size()){
            const auto findedWord = textData[i-offset];
            std::cout<< findedWord.line <<", "<<findedWord.pos<<"\n";
        }
    }
    return 0;
}