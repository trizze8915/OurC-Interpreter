# include <iostream>
# include <vector>

using namespace std ;

void Test() {
  cout << "hello\n" ;
}

void TT() {
  cout << "hi\n" ;
}

int main() {
  int j = 5 ;
  char a[j] = {'a','b','c','d','u'} ;
  cout << a[4] ;
  Test(), TT() ;
  vector<int>temp ;
  temp.push_back( 5 ) ;
  temp.push_back( 2 ) ;
  temp.push_back( 4 ) ;
  temp.push_back( 3 ) ;
  cout << temp.size() << temp[0] ;
  temp.clear() ;
  cout << temp.size() << temp[0] ;
  temp.push_back( 2 ) ;
  cout << temp.size() << endl ; 
  vector<int> yy ;
  yy.assign(temp.begin(), temp.end()) ;
  cout << yy.size() << yy[1] ;
  yy.clear() ;
  cout << yy.size() << yy[1] ; 

} // main() 
