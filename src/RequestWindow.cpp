#include "../include/RequestWindow.h"
#include <stdexcept>
using namespace std ;

ReqWindow::ReqWindow(int cap)
{
    if(cap <= 0)
    {
        throw invalid_argument("Window capacity must be positive") ;
    }
    capacity = cap ; 
    start = 0 ; 
    count = 0  ;
    requests.resize(capacity); 
}

void ReqWindow::addRequest(const string& key)
{
    if(count < capacity)
    {
        int index = (start + count) % capacity;
        requests[index] = key ; 
        count++ ; 
    }
    else
    {
        requests[start] = key ; 
        start = ( start + 1) % capacity ;
    }
}

bool ReqWindow::isFull() const
{
    return count == capacity ; 
}

int ReqWindow::getsize() const 
{
    return count ;
}

vector<string> ReqWindow::getRequests() const
{
    vector<string> result ; 
    for(int i = 0 ; i < count ; i++)
    {
        int index = (start + i ) % capacity ;
        result.push_back(requests[index]) ;
    }
    return result ;
}

void ReqWindow::clear()
{
    start = 0 ; 
    count = 0 ;
}