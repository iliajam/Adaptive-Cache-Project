#ifndef REQUESTWINDOW_H 
#define REQUESTWINDOW_H

#include <vector>
#include <string> 

class ReqWindow{
    public : 
        ReqWindow(int cap); 
        void addRequest(const std::string& key) ; 
        bool isFull() const ; 
        int getsize() const ;
        std::vector<std::string> getRequests() const ;
        void clear() ;
    private : 
        std::vector<std::string> requests ;
        int capacity ; 
        int count ; 
        int start ; 
};

#endif 
