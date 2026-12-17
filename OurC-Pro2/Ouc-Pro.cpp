# include <iostream>
# include <string>
# include <vector>
# include <iomanip>
# include <stdlib.h>
// In PAL file.get need to change to cin >> char 
// file.eof() need to change to cin.eof()

enum Type { ID, CONSTANT, INT, FLOAT, CHAR, STRING, BOOL, VOID, IF, ELSE, WHILE, DO, RETURN, LEFT_PAREN, 
            RIGHT_PAREN, LEFT_MID_PAREN, RIGHT_MID_PAREN, LEFT_BIG_PAREN, RIGHT_BIG_PAREN, BIG, GE, RS, 
            SMALL, LE, LS, PLUS, PE, PP, MINUS, ME, MM, MULTIPLICATION, TE, DIVISION, DE, ASSIGN, EQ, 
            MOD, RE, NOT, NEQ, BIT_AND, AND, BIT_OR, OR, EX_OR, DOT, COLON, SEMICOLON, QUESTION, TRUE,
            FALSE, ERROR, QUIT, END_OF_FILE, NOTHING
} ;
// ^ : EX_OR, , : DOT, ? : QUESTION, ! : NOT, : : COLON, BIT_AND : &, BIT_OR : | 
enum Error { UNRECOGNIZED_CHAR, UNDEFINE_ID, UNEXPECTED_TOKEN, DIVIDE_ZERO, NO_ERROR } ;

using namespace std ;

// fstream File ;

bool gRecordCpstat ;
vector<string>gVector ;

struct Token {
  Type tokenType  ;  
  float tokenValue ;
};

struct IDTable {
  string content ;
  float value ;
  Type type ;
};

struct Parameter {
  string name ;
  Type type ;
  bool reference ;
  int array_size ;
};
 
struct Token_Info {
  Type tokenType  ;  
  float tokenValue ;
  string tokenContent ;
};

struct FunctTAB {
  string name ;
  Type type ;
  vector<Parameter> argument ;
  vector<string>cpStat ;
};

struct DefineMessage {
  bool reDefine ;
  string name ; 
} ;  

struct ReadyFun {
  string name ;
  vector<string>arg ;
};

class Scaner {
  int mNumOfColumn ;
  string mCurToken ;
  // , mCurPeekToken ;
  Type mPeekType ;
  float mPeekValue ;  
  bool mInFunCp ;
  bool mHaveToken ;
  bool mFirstComment ;
  
  void GetNoWhiteSpaceChar() ;
  void GetNum( Type& tokenType, float& tokenValue ) ;
  void GetIdent( Type& tokenType, float& tokenValue ) ;
  void GetOtherToekn( Type& tokenType, float& tokenValue ) ;
  void Run() ;
  vector<Token_Info>mToken_series ;
public:
  bool mFirstPeek ;
  string mCurPeekToken  ;
  char mCurCh ;
  char mPreCh ;
  int mNumOfLine ;
  void SetInFunCp( bool temp ) {
    mInFunCp = temp ;
  } // SetInFunCp()

  void GetChar() ;
  bool mFloat_OP ; //  decide do int  operation or  float operation  
  void Init() ;
  void ErrorSkip() ;
  void Flush() ;
  int GetLine() ;
  void GetToken( Type& tokenType, float& tokenValue ) ;
  string GetCurToken() ;
  void PeekToken( Type& tokenType, float& tokenValue ) ;  
  bool IsDigit( char ch ) ;
  bool IsLetter( char ch ) ;
  bool IsWhiteSpace( char ch ) ;
  bool IsOtherToken( char ch ) ;
  bool GetFloat() ;

};

class Parser {
  bool mRecordCpstat ;
  Scaner mScaner ;
  bool mStat ;
  bool mIsDone ;  // init false   是不是Done() 要執行 
  bool mInFundef ; // inti false  是不是在function define 裡面 
  bool mInFunctCp ;
  bool mIsFunPara ; // inti false 
  bool mIsfuncCallArg ;  // 是不是 function call
  string mFunCallName ;
  vector<string>mFuncCallArg ; // fuction call 中pass的參數 
  vector<string> mFunPara ;
  string mUnDefineToken ;
  string mDefFunction ;
  vector<Parameter>mGlobalVar ;
  vector<Parameter>mCurArg ;
  vector<Parameter>mCurVar ;
  vector<FunctTAB>mGlobalFunct ;
  vector<string>mCurCPState ;
  vector<DefineMessage> mDefineVarInfo ; // define 結束要清空  
  DefineMessage mFuncDef ; // define 結束要清空 
  bool Compare( string str ) ;
public:
  void PrintSpace( bool temp, int num ) ;
  void Unary_exp( bool &correct, float &value ) ;
  void Signed_unary_exp( bool &correct, float &value ) ;
  void Unsigned_unary_exp( bool &correct, float &value ) ;
  void ErrorHandle_UnExpectToken( Type tokenType ) ;  
  void ErrorHandle_UnDefineID() ;
  void Expression( bool &correct, float &value ) ;
  bool Type_specifier( Type tokenType ) ;
  void Definition( bool &correct ) ; 
  void FunctDef_No_ID( bool &correct, float &value ) ;
  void Rest_of_declarators( bool &correct, float &value, string name, Type type ) ; 
  bool IsConstant( Type tokenType ) { 
    if ( tokenType == CONSTANT ) 
      return true ; 
    return false ;
  } // IsConstant()

  void CheckReDefine( string functionName, FunctTAB temp ) ;
  void CheckReDefineVar() ;
  void Funct_def_declar( bool &correct, float &value, string functionName, Type type ) ;
  void Formal_parameter_list( bool &correct, float &value ) ;
  void Declaration( bool &correct, float &value ) ;
  void Statement( bool &correct, float &value ) ;
  void Basic_expression( bool &correct, float &value ) ;
  void Compound_statement( bool &correct, float &value ) ;
  bool IsAssign_operator( Type type ) ;
  void Rest_ID_started_basic_exp( bool &correct, float &value, string name ) ;
  void PPMM_ID_started_basic_exp( bool &correct, float &value ) ;
  void Actual_parameter_list( bool &correct, float &value ) ;
  void Romce_and_romloe( bool &correct, float &value ) ;
  void Rest_logical_OR_exp( bool &correct, float &value ) ;
  void Logical_AND_exp( bool &correct, float &value ) ;
  void Rest_logical_AND_exp( bool &correct, float &value ) ; 
  void Bit_OR_exp( bool &correct, float &value ) ;
  void Rest_bit_OR_exp( bool &correct, float &value ) ;
  bool IsSign( Type type ) ; 
  void Bit_ex_OR_exp( bool &correct, float &value ) ;
  void Rest_bit_ex_OR_exp( bool &correct, float &value ) ; 
  void Bit_AND_exp( bool &correct, float &value ) ;
  void Rest_bit_AND_exp( bool &correct, float &value ) ; 
  void Equality_exp( bool &correct, float &value ) ;
  void Rest_Equality_exp( bool &correct, float &value ) ;
  void Relational_exp( bool &correct, float &vlaue ) ;
  void Rest_relational_exp( bool &correct, float &value ) ;
  void Shift_exp( bool &correct, float &value ) ;
  void Rest_shift_exp( bool &correct, float &value ) ; 
  void Additive_exp( bool &correct, float &value ) ;
  void Rest_additive_exp( bool &correct, float &value ) ;
  void Mult_exp( bool &correct, float &value ) ;
  void Rest_mult_exp( bool &correct, float &value ) ; 
  bool FindID( string name ) ;
  bool FindIDandArg() ;
  void ListAllVar() ;
  void ListAllFunct() ;
  void ListFunct() ;
  void ListVar() ;

  void Init() {
    bool defCorrect, stateCorrect ;
    float tokenValue, stateValue  ;
    Type tokenType ;
    mIsDone = false ;
    mScaner.Init() ;
    mStat = false ;
    cout << "Our-C running ...\n" ;
    mScaner.PeekToken( tokenType, tokenValue ) ;
    while ( !mIsDone && !cin.eof() ) {
      cout << "> " ;
      if ( Type_specifier( tokenType ) || tokenType == VOID ) {
        Definition( defCorrect ) ;
        if ( defCorrect ) {
          if ( mFuncDef.name != "" ) {  // function define
            if ( mFuncDef.reDefine ) 
              cout << "New definition of " << mFuncDef.name << " entered ...\n" ;
            else
              cout << "Definition of " << mFuncDef.name << "()" <<  " entered ...\n" ;
            mFuncDef.name = "" ; // reset  
          } // if()
          else if ( mDefineVarInfo.size() != 0 ) {  // var define
            for ( int i = 0 ; i < mDefineVarInfo.size() ; i ++ ) {
              if ( mDefineVarInfo[i].reDefine ) 
                cout << "New definition of " << mDefineVarInfo[i].name << " entered ...\n" ;
              else
                cout << "Definition of " << mDefineVarInfo[i].name << " entered ...\n" ;
            } // for() 

            mScaner.Init() ; 
            mDefineVarInfo.clear() ;
          } // if()  
        } // if()
      } // if()
      else {  // Statement
        mStat = true ;
        Statement( stateCorrect, stateValue ) ;
        if ( stateCorrect && !mIsDone )  
          cout << "Statement executed ...\n" ;
      } // else

      if ( !mIsDone ) {
        mScaner.Init() ;
        mFunCallName = "" ; 
        mFuncCallArg.clear() ;
        // cout << "line: " << mScaner.mNumOfLine << endl ;
        mScaner.mFirstPeek = true ;
        mScaner.PeekToken( tokenType, tokenValue ) ; 
        mScaner.mFirstPeek = false ;
        mStat = false ;
        // cout << "l22ine: " << mScaner.mCurPeekToken << mScaner.mNumOfLine << endl ;
      } // if()
    } // while()
 
    cout << "Our-C exited ...\n" ;
  } // Init() 
};

void Scaner::Flush() {
  mToken_series.clear() ;
  mFloat_OP = false ;
} // Scaner::Flush()

bool Scaner::IsLetter( char ch ) {
  if ( ch >= 'a' && ch <= 'z' )
    return true ;
  else if ( ch >= 'A' && ch <= 'Z' )
    return true ;
  return false ;
} // Scaner::IsLetter()

bool Scaner::IsWhiteSpace( char ch ) {
  if ( ch == '\n' || ch == '\t' || ch == ' ' ) 
    return true ;
  return false ;
} // Scaner::IsWhiteSpace()

bool Scaner::IsDigit( char ch ) {
  if ( ch >= '0' && ch <= '9' )
    return true ;
  return false ;
} // Scaner::IsDigit()

void Scaner::Init() {
  mNumOfLine = 1 ;
  mFirstComment = true ; 
  mHaveToken = false ;
  mNumOfColumn = 0 ;
  mFloat_OP = false ; 
  mCurCh = '\0', mPreCh = '\0' ;
  mCurToken = "" ;
  mCurPeekToken = "" ; 
  mInFunCp = false ;
  Type temp ;
  float a ;
} // Scaner::Init() 

void Scaner::GetChar() { 
  // keep track of line number and column number
  if ( mPreCh == '\0' ) {
    cin.get( mCurCh ) ;  // mCurCh = File.get() ;
    if ( cin.eof() )   //  set EOF signal but how to set ??
      return ;
    else {
      if ( mCurCh == '\n' ) 
        mNumOfLine++ ;  
    } // else
  } // if()
  else {
    mCurCh = mPreCh ;
    mPreCh = '\0' ;
  } // else 

  // cout << mNumOfLine << "-" << mCurCh << endl ;
} // Scaner::GetChar()

string Scaner::GetCurToken() {
  return mCurToken ;  
} // Scaner::GetCurToken()

void Scaner::ErrorSkip() { // skip other token after Error token until line-enter
  char ch = '\0' ;
  while ( mCurCh != '\n' && !cin.eof() ) {  // if car hide code maybe to check here !
    GetChar() ;
  } // while()

  mCurCh = '\0' ; 
  mPreCh = '\0' ;
  mCurToken = "" ;
  mCurPeekToken = "" ;
  mPeekValue = 0.0 ;
} // Scaner::ErrorSkip()

void Scaner::GetNoWhiteSpaceChar() {
  // get the next non-white-space char and " skip comment " !! 
  GetChar() ;
  while ( ( IsWhiteSpace( mCurCh ) && !cin.eof() ) || ( mCurCh == '/' && cin.peek() == '/' )  ) { 
    if ( mCurCh == '/' && cin.peek() == '/' ) {
      while ( mCurCh != '\n' && !cin.eof() )
        GetChar() ;
    } // if()

    GetChar() ;  
  } // while()  
} // Scaner::GetNoWhiteSpaceChar()

void Scaner::GetNum( Type& tokenType, float& tokenValue ) {
  if ( mCurCh == '.' ) {  // start with dot
    mCurToken = mCurToken + mCurCh ;  
    mFloat_OP = true ;
    GetChar() ;
    while ( IsDigit( mCurCh ) && !cin.eof() ) {
      mCurToken = mCurToken + mCurCh ;
      GetChar() ;
    } // while()
    
    if ( !cin.eof() && !IsWhiteSpace( mCurCh ) ) {  // record previous char to escape while loop
      mPreCh = mCurCh ;
      mCurCh = '\0' ;
    } // if()
    
    if ( mCurToken == "." ) {  
      cout << "Line " << mNumOfLine << " : " << "Unrecognized token with first char : \'" ;
      cout << mCurToken << "\'" << endl ;
      // cout << "Unrecognized token with first char : \'" << mCurToken << "\'" << endl ;
      ErrorSkip() ;
      mFloat_OP = false ;
      tokenType = ERROR ; 
      tokenValue = 0.0 ;
      return ;
    } // if()
    
    mFloat_OP = true ;
    tokenType = CONSTANT ;
    tokenValue = atof( mCurToken.c_str() ) ;
  } // if()
  else {   // start with digit
    int dot = 0 ; 
    while ( ( IsDigit( mCurCh ) || ( mCurCh == '.' && dot <= 1 ) ) && !cin.eof() ) {
      mCurToken = mCurToken + mCurCh ;
      GetChar() ;
      if ( mCurCh == '.' ) 
        dot ++ ;
    } // while()
    
    if ( dot == 1 ) {
      mFloat_OP = true ;
      tokenType = CONSTANT ;
    } // if()
    else {
      tokenType = CONSTANT ;
    } // else

    if ( !cin.eof() && !IsWhiteSpace( mCurCh ) ) {  // record previous char to escape while loop
      mPreCh = mCurCh ;
      mCurCh = '\0' ;
    } // if()
    

    tokenValue = atof( mCurToken.c_str() ) ;
  } // else
  
  Token_Info temp ;
  temp.tokenContent = mCurToken ;
  temp.tokenValue = tokenValue ;
  temp.tokenType = tokenType ;
  mToken_series.push_back( temp ) ;
} // Scaner::GetNum()

int Scaner::GetLine() {
  return mNumOfLine ;
} // Scaner::GetLine()

bool Scaner::GetFloat() {
  return mFloat_OP ;
} // Scaner::GetFloat()

void Scaner::GetIdent( Type& tokenType, float& tokenValue ) {
  while ( ( IsDigit( mCurCh ) || IsLetter( mCurCh ) || mCurCh == '_' ) && !cin.eof() ) {
    mCurToken = mCurToken + mCurCh ;
    GetChar() ;
  } // while() 
  

  if ( !cin.eof() && !IsWhiteSpace( mCurCh ) ) {
    mPreCh = mCurCh ;
    mCurCh = '\0' ;
  } // if()

  if ( mCurToken == "true" ) {
    // tokenType = TRUE ;
    tokenType = CONSTANT ;
    tokenValue = 1 ;
  } // if()
  else if ( mCurToken == "false" ) {
    // tokenType = FALSE ;
    tokenType = CONSTANT ;
    tokenValue = 0 ;
  } // if()
  else if ( mCurToken == "int" )
    tokenType = INT ;
  else if ( mCurToken == "float" )
    tokenType = FLOAT ;
  else if ( mCurToken == "bool" )
    tokenType = BOOL ;
  else if ( mCurToken == "char" )
    tokenType = CHAR ;
  else if ( mCurToken == "string" )
    tokenType = STRING ;
  else if ( mCurToken == "void" )
    tokenType = VOID ;
  else if ( mCurToken == "if" )
    tokenType = IF ;
  else if ( mCurToken == "else" )
    tokenType = ELSE ;
  else if ( mCurToken == "while" )
    tokenType = WHILE ;
  else if ( mCurToken == "do" )
    tokenType = DO ;
  else if ( mCurToken == "return" )
    tokenType = RETURN ;
  else 
    tokenType = ID ;

  Token_Info temp ;
  temp.tokenContent = mCurToken ;
  temp.tokenValue = 0.0 ;
  temp.tokenType = tokenType ;
  mToken_series.push_back( temp ) ;  
} // Scaner::GetIdent()

void Scaner::GetOtherToekn( Type& tokenType, float& tokenValue ) {
  if ( mCurCh == '<' ) {  //  <= , <<, < ( LE, LS, SMALL )
    if ( cin.peek() == '=' ) {
      tokenType = LE ;
      mCurToken = "<=" ;
      GetChar() ; 
    } // if()
    else if ( cin.peek() == '<' ) { 
      tokenType = LS ;
      mCurToken = "<<" ;
      GetChar() ; 
    } // if()
    else {
      tokenType = SMALL ;
      mCurToken = "<" ;     
    } // else
  } // if()
  else if ( mCurCh == '>' ) {  // >=, >>, >  ( GE, RS, BIG )
    if ( cin.peek() == '=' ) {
      tokenType = GE ;
      mCurToken = ">=" ;
      GetChar() ; 
    } // if()
    else if ( cin.peek() == '>' ) {
      tokenType = RS ;
      mCurToken = ">>" ;
      GetChar() ; 
    } // if()
    else {
      tokenType = BIG ;
      mCurToken = ">" ;   
    } // else
  } // if()
  else if ( mCurCh == '+' ) { // ++, +=, + ( PP, PE, PLUS )
    if ( cin.peek() == '+' ) {
      tokenType = PP ;
      mCurToken = "++" ;
      GetChar() ; 
    } // if()
    else if ( cin.peek() == '=' ) {
      tokenType = PE ;
      mCurToken = "+=" ;
      GetChar() ; 
    } // if()
    else {
      tokenType = PLUS ;
      mCurToken = "+" ;    
    } // else
  } // if()
  else if ( mCurCh == '-' ) { // --, -=, - ( MM, ME, MINUS )
    if ( cin.peek() == '-' ) {
      tokenType = MM ;
      mCurToken = "--" ;
      GetChar() ;   
    } // if()
    else if ( cin.peek() == '=' ) {
      tokenType = ME ;
      mCurToken = "-=" ;
      GetChar() ;   
    } // if()
    else {
      tokenType = MINUS ;
      mCurToken = "-" ;    
    } // else
  } // if()
  else if ( mCurCh == '*' ) { // *=, * ( TE, MULTIPLICATION ) 
    if ( cin.peek() == '=' ) {
      tokenType = TE ;
      mCurToken = "*=" ;
      GetChar() ;   
    } // if()
    else {  
      tokenType = MULTIPLICATION ;
      mCurToken = "*" ;   
    } // else
  } // if()
  else if ( mCurCh == '/' && cin.peek() != '/' ) {  // /=, / ( DE, DIVISION )
    if ( cin.peek() == '=' ) {
      tokenType = DE ;
      mCurToken = "/=" ;
      GetChar() ;   
    } // if()
    else {
      tokenType = DIVISION ;
      mCurToken = "/" ;   
    } // else
  } // if()
  else if ( mCurCh == '=' ) {  // ==, = ( EQ, ASSIGN )
    if ( cin.peek() == '=' ) {
      tokenType = EQ ;
      mCurToken = "==" ;
      GetChar() ; 
    } // if()  
    else {
      tokenType = ASSIGN ;
      mCurToken = "=" ;
    } // else
  } // if()
  else if ( mCurCh == '%' ) {  // %=, % ( RE, MOD )
    if ( cin.peek() == '=' ) {
      tokenType = RE ;
      mCurToken = "%=" ;
      GetChar() ; 
    } // if()
    else {
      tokenType = MOD ;
      mCurToken = "%" ;
    } // else
  } // if()
  else if ( mCurCh == '!' ) {  // !=, ! ( NEQ, NOT )
    if ( cin.peek() == '=' ) {
      tokenType = NEQ ;
      mCurToken = "!=" ;
      GetChar() ; 
    } // if()
    else {
      tokenType = NOT ;
      mCurToken = "!" ;
    } // else
  } // if()
  else if ( mCurCh == '&' ) { // &&, & ( AND, BIT_AND )
    if ( cin.peek() == '&' ) {
      tokenType = AND ;
      mCurToken = "&&" ;
      GetChar() ; 
    } // if()
    else {
      tokenType = BIT_AND ;
      mCurToken = "&" ;
    } // else
  } // if() 
  else if ( mCurCh == '|' ) { // ||, | ( OR, BIT_OR )
    if ( cin.peek() == '|' ) {
      tokenType = OR ;
      mCurToken = "||" ;  
      GetChar() ; 
    } // if()
    else {
      tokenType = BIT_OR ;
      mCurToken = "|" ;  
    } // else
  } // if() 
  else if ( mCurCh == ';' ) { // ; ( SEMICOLON )
    tokenType = SEMICOLON ;
    mCurToken = ";" ;    
  } // if() 
  else if ( mCurCh == ':' ) { // : ( COLON )
    tokenType = COLON ;
    mCurToken = ":" ;  
  } // if() 
  else if ( mCurCh == '?' ) {  // ? ( QUESTION )
    tokenType = QUESTION ;
    mCurToken = "?" ;  
  } // if()  
  else if ( mCurCh == ',' ) {  // , ( DOT )
    tokenType = DOT ;
    mCurToken = "," ;  
  } // if()  
  else if ( mCurCh == '^' ) {  // ^ ( CARET )
    tokenType = EX_OR ;
    mCurToken = "^" ;  
  } // if()
  else if ( mCurCh == '(' ) {
    tokenType = LEFT_PAREN ;
    mCurToken = "(" ;    
  } // if()
  else if ( mCurCh == ')' ) {
    tokenType = RIGHT_PAREN ;
    mCurToken = ")" ;   
  } // if()
  else if ( mCurCh == '[' ) {
    tokenType = LEFT_MID_PAREN ;
    mCurToken = "[" ;   
  } // if()
  else if ( mCurCh == ']' ) {
    tokenType = RIGHT_MID_PAREN ;
    mCurToken = "]" ;   
  } // if()
  else if ( mCurCh == '{' ) {
    tokenType = LEFT_BIG_PAREN ;
    mCurToken = "{" ;   
  } // if()
  else if ( mCurCh == '}' ) {
    tokenType = RIGHT_BIG_PAREN ;
    mCurToken = "}" ;   
  } // if()
  else if ( mCurCh == '\'' ) {
    GetChar() ;
    mCurToken = mCurCh ;
    GetChar() ; 
    if ( mCurCh != '\'' )
      ; // maybe error ? 
    tokenType = CONSTANT ;
    tokenValue = 888 ; 
  } // if()
  else if ( mCurCh == '\"' ) {
    // mCurToken = "" ;
    GetChar() ;
    tokenType = CONSTANT ;
    tokenValue = 999 ;
    while ( mCurCh != '\"' ) {
      // tokenType = STRING ;
      if ( mCurCh == '\\' ) {
        if ( cin.peek() == 't' ) {
          mCurToken = mCurToken + '\t' ;
          GetChar() ;  
        } // if() 
        else if ( cin.peek() == 'n' ) {
          mCurToken = mCurToken + '\n' ;
          GetChar() ; 
        } // if()
        else if ( cin.peek() == '\\' ) {
          mCurToken = mCurToken + '\\' ;
          GetChar() ; 
        } // if() 
        else if ( cin.peek() == '\'' ) {
          mCurToken = mCurToken + '\'' ;
          GetChar() ; 
        } // if()
        else if ( cin.peek() == '\"' ) {
          mCurToken = mCurToken + '\"' ;
          GetChar() ; 
        } // if()
        else 
          mCurToken = mCurToken + mCurCh ;
      } // if()
      else
        mCurToken = mCurToken + mCurCh ;
      GetChar() ;    
    } // while()   
  } // if() 
  else {
    cout << "Line " << mNumOfLine << " : " << "Unrecognized token with first char : \'" ;
    cout << mCurToken << "\'" << endl ;
    // cout << "Unrecognized token with first char : \'" << mCurCh << "\'" << endl ;
    tokenType = ERROR ; // Error Unrecognized token
    ErrorSkip() ;
    return ;
  } // else
  
  Token_Info temp ;
  temp.tokenContent = mCurToken ;
  temp.tokenValue = 0.0 ;
  temp.tokenType = tokenType ;
  mToken_series.push_back( temp ) ;
} // Scaner::GetOtherToekn()

void Scaner::GetToken( Type& tokenType, float& tokenValue ) {  
  // GetToken() returns an "EOF" if there is no next input token.
  // tokenValue List :  STRING -> 999, Char -> 888, bool(true) -> 1 , bool( false ) -> 0  
  mCurToken = "" ;
  mFirstComment = false ;
  if ( mCurPeekToken != "" ) {  
    mCurToken = mCurPeekToken ; 
    mCurPeekToken = "" ;
    tokenType = mPeekType ;
    tokenValue = mPeekValue ;
    return ;
  } // if()
  
  GetNoWhiteSpaceChar() ;
  if ( cin.eof() ) {
    tokenType = END_OF_FILE ; // EOF
  } // if()
  else if ( IsDigit( mCurCh ) || mCurCh == '.' ) {
    GetNum( tokenType, tokenValue ) ;
  } // if()
  else if ( IsLetter( mCurCh ) ) {
    GetIdent( tokenType, tokenValue ) ;
  } // if()
  else { // if ( IsOtherToekn( mCurCh ) )
    GetOtherToekn( tokenType, tokenValue ) ;  // maybe involve Error Unrecognized token 
  } // else

  if ( mInFunCp ) {
    gVector.push_back( mCurToken ) ; 
  } // if() 

  mHaveToken = true ;
} // Scaner::GetToken() 

void Scaner::PeekToken( Type& tokenType, float& tokenValue ) {
  string temp = mCurToken ;
  GetToken( tokenType, tokenValue ) ;
  if ( tokenType == END_OF_FILE || tokenType == ERROR ) {
    mPeekType = tokenType ;
    mCurPeekToken = "" ;
  } // if()
  else {
    mPeekType = tokenType ;
    mPeekValue = tokenValue ;
    mCurPeekToken = mCurToken ;
  } // else

  mCurToken = temp ;
} // Scaner::PeekToken()

void Parser::Compound_statement( bool &correct, float &value ) {
  mRecordCpstat = true ;
  gRecordCpstat = true ;
  Type tokenType ;
  float tokenValue, decValue, stateValue ;
  bool decCorrect, statCorrect ;
  mScaner.GetToken( tokenType, tokenValue ) ; // Get LEFT_BIG_PAREN 
  if ( tokenType != LEFT_BIG_PAREN ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType != RIGHT_BIG_PAREN ) {
    if ( Type_specifier( tokenType ) ) {
      Declaration( decCorrect, decValue ) ;
      if ( !decCorrect ) {
        correct = false ; 
        value = 0.0 ;
        return ;
      } // if()
    } // if()
    else {
      Statement( statCorrect, stateValue ) ;
      if ( !statCorrect ) {
        correct = false ; 
        value = 0.0 ;
        return ;
      } // if()
    } // else

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while ()
    
  mScaner.GetToken( tokenType, tokenValue ) ; // Get RIGHT_BIG_PAREN
  correct = true ;
  gRecordCpstat = false ;
  value = 0.0 ;
} // Parser::Compound_statement()

void Parser::ErrorHandle_UnExpectToken( Type tokenType ) {
  char ch ; 
  /*
  if ( tokenType == ID  || tokenType == CONSTANT || tokenType == ELSE || tokenType == WHILE ||
       tokenType == DO || tokenType == IF || tokenType == RETURN )
    if ( mScaner.mCurCh == '\n' )
      mScaner.mNumOfLine-- ;
  */
  if ( mScaner.mCurCh == '\n' )
    mScaner.mNumOfLine-- ;

  // cout << tokenType << endl ;
  if ( tokenType != ERROR && tokenType != END_OF_FILE && tokenType != END_OF_FILE ) {
    string errorToken = mScaner.GetCurToken() ;
    cout << "Line " << mScaner.GetLine() << " : unexpected token : \'" <<  errorToken << "\'" << endl ;
    mScaner.ErrorSkip() ;
  } // if()
} // Parser::ErrorHandle_UnExpectToken()

bool Parser::Type_specifier( Type tokenType ) {
  if ( tokenType == STRING || tokenType == INT || tokenType == BOOL || tokenType == CHAR
       || tokenType == FLOAT )
    return true ;
  else 
    return false ;
} // Parser::Type_specifier()

void Parser::FunctDef_No_ID( bool &correct, float &value ) {
  // FunctDef_No_ID : '(' [ VOID | formal_parameter_list ] ')' compound_statement 
  Type tokenType ;
  float tokenValue, cpStateValue, formalParaValue ;
  bool cpStateCorrect, formalParaCorrect ;
  mScaner.GetToken( tokenType, tokenValue ) ;
  if ( tokenType != LEFT_PAREN ) {
    correct = false ;
    value = 0.0 ;
    ErrorHandle_UnExpectToken( tokenType ) ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  if ( tokenType != RIGHT_PAREN && tokenType != VOID ) {
    Formal_parameter_list( formalParaCorrect, formalParaValue ) ;
    if ( !formalParaCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ; 
    } // if()

    mScaner.GetToken( tokenType, tokenValue ) ;
    if ( tokenType != RIGHT_PAREN ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    mInFunctCp = true ; 
    mScaner.SetInFunCp( mInFunctCp ) ;
    Compound_statement( cpStateCorrect, cpStateValue ) ;
    mCurVar.clear() ;
    mInFunctCp = false ; 
    mScaner.SetInFunCp( mInFunctCp ) ;
    if ( !cpStateCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if() 

    correct = true ;
    return ;
  } // if()
  else if ( tokenType == RIGHT_PAREN ) {
    mCurArg.clear() ; // set mCurArg is 0 ( size == 0 )
    mScaner.GetToken( tokenType, tokenValue ) ; // Get  RIGHT_PAERN
    mInFunctCp = true ; 
    mScaner.SetInFunCp( mInFunctCp ) ;
    Compound_statement( cpStateCorrect, cpStateValue ) ;
    mCurVar.clear() ;
    mInFunctCp = false ; 
    mScaner.SetInFunCp( mInFunctCp ) ;
    if ( !cpStateCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if() 

    correct = true ;
    return ;
  } // if()
  else {
    mScaner.GetToken( tokenType, tokenValue ) ; // Get  VOID 
    Parameter temp ;
    temp.type = VOID ;
    mCurArg.push_back( temp ) ;
    mScaner.GetToken( tokenType, tokenValue ) ; // Get  RIGHT_PAERN
    if ( tokenType != RIGHT_PAREN ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if() 

    mInFunctCp = true ; 
    mScaner.SetInFunCp( mInFunctCp ) ;
    Compound_statement( cpStateCorrect, cpStateValue ) ;
    mCurVar.clear() ;
    mInFunctCp = false ; 
    mScaner.SetInFunCp( mInFunctCp ) ;
    if ( !cpStateCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if() 

    correct = true ;
    return ;
  } // else 
} // Parser::FunctDef_No_ID()

void Parser::Definition( bool &correct ) {
  // 在user input會先peektoken看是要不要進define, 也就是說進這個function代表下個token"一定"是型別 
  //     :           VOID Identifier function_definition_without_ID 
  //     | type_specifier Identifier function_definition_or_declarators

  Type tokenType, functionType ;
  float tokenValue, functDef_No_IDValue, funct_def_delarValue ;
  bool functDef_No_IDCorrect, funct_def_delarCorrect ;
  mScaner.GetToken( tokenType, tokenValue ) ;  // Get VOID or type_specifial
  string functionName = "" ;
  if ( tokenType == VOID ) {
    mScaner.GetToken( tokenType, tokenValue ) ;  // Get ID
    if ( tokenType != ID ) {
      correct = false ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()
    
    functionName = mScaner.GetCurToken() ;
    FunctDef_No_ID( functDef_No_IDCorrect, functDef_No_IDValue ) ;
    if ( !functDef_No_IDCorrect ) {
      correct = false ;
      mCurArg.clear() ;
      // mCurCPState.clear() ;
      gVector.clear() ;
      return ;
    } // if()
    
    correct = true ;
    FunctTAB temp ;
    temp.name = functionName ;
    temp.type = VOID ;
    temp.argument.assign( mCurArg.begin(), mCurArg.end() ) ; 
    // temp.cpStat.assign( mCurCPState.begin(), mCurCPState.end() ) ; 
    temp.cpStat.assign( gVector.begin(), gVector.end() ) ; 
    CheckReDefine( functionName, temp ) ;  // use vector<DefineMessage> mDefineInfo ; 
    mCurArg.clear() ;
    gVector.clear() ;
    // mCurCPState.clear() ;
  } // if()
  else { // tokenType == STRING || BOOL || INT || CHAR || FLOAT
    functionType = tokenType ;
    mScaner.GetToken( tokenType, tokenValue ) ;  // Get ID 
    if ( tokenType != ID ) {
      correct = false ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()
    
    functionName = mScaner.GetCurToken() ; 
    Funct_def_declar( funct_def_delarCorrect, funct_def_delarValue, functionName, functionType ) ;
    if ( !funct_def_delarCorrect ) {
      correct = false ;
      return ;
    } // if()

    correct = true ;
  } // else
} // Parser::Definition()

void Parser::CheckReDefine( string functionName, FunctTAB temp ) {
  mFuncDef.name = functionName ;
  for ( int i = 0 ; i < mGlobalFunct.size() ; i++ ) {
    if ( mGlobalFunct[i].name == functionName ) {
      mFuncDef.reDefine = true ;
      mGlobalFunct[i].type = temp.type ;
      mGlobalFunct[i].argument.assign( temp.argument.begin(), temp.argument.end() ) ;
      mGlobalFunct[i].cpStat.assign( temp.cpStat.begin(), temp.cpStat.end() ) ; 
      return ;
    } // if()
  } // for

  mFuncDef.reDefine = false ;
  mGlobalFunct.push_back( temp ) ;
} // Parser::CheckReDefine() 

void Parser::CheckReDefineVar() {
  DefineMessage temp ; 
  for ( int i = 0 ; i < mCurVar.size() ; i ++ ) {
    temp.name =  mCurVar[i].name ;
    temp.reDefine = false ; 
    for ( int j = 0 ; j < mGlobalVar.size() ; j ++ ) {
      if ( mCurVar[i].name == mGlobalVar[j].name ) {
        mGlobalVar[j].type = mCurVar[i].type ;
        mGlobalVar[j].array_size = mCurVar[i].array_size ;
        mGlobalVar[j].reference = false ;
        temp.reDefine = true ;
      } // if() 
    } // for()
    
    if ( !temp.reDefine ) 
      mGlobalVar.push_back( mCurVar[i] ) ;
    mDefineVarInfo.push_back( temp ) ; 
  } // for()

  mCurVar.clear() ;
} // Parser::CheckReDefineVar() 

void Parser::Funct_def_declar( bool &correct, float &value, string name, Type type ) {
   // : function_definition_without_ID
   //  | rest_of_declarators
  Type tokenType ;
  float tokenValue, functDef_No_IDValue, rest_of_decValue ;
  bool functDef_No_IDCorrect, rest_of_decCorrect ;
  mScaner.PeekToken( tokenType, tokenValue ) ;
  if ( tokenType != LEFT_PAREN && tokenType != LEFT_MID_PAREN && tokenType != DOT 
       && tokenType != SEMICOLON ) {
    correct = false ;
    value = 0.0 ;
    mScaner.GetToken( tokenType, tokenValue ) ; // Get ERROR token
    ErrorHandle_UnExpectToken( tokenType ) ;
    return ;
  } // if()

  if ( tokenType == LEFT_PAREN ) { // Define
    FunctDef_No_ID( functDef_No_IDCorrect, functDef_No_IDValue ) ;
    if ( !functDef_No_IDCorrect ) {
      correct = false ;
      value = 0.0 ;
      mCurArg.clear() ;
      // mCurCPState.clear() ;
      gVector.clear() ;
      return ;
    } // if()

    correct = true ;
    FunctTAB temp ;
    temp.name = name ;
    temp.type = type ;
    temp.argument.assign( mCurArg.begin(), mCurArg.end() ) ; 
    // temp.cpStat.assign( mCurCPState.begin(), mCurCPState.end() ) ; 
    temp.cpStat.assign( gVector.begin(), gVector.end() ) ; 
    CheckReDefine( name, temp ) ;  
    mCurArg.clear() ;
    gVector.clear() ;
    // mCurCPState.clear() ;
    return ;
  } // if()
  else { // "Declar" ;  下個topken 會是 '[' or ',' or ';' ( 尚未get ) 
    Rest_of_declarators( rest_of_decCorrect, rest_of_decValue, name, type ) ;
    if ( !rest_of_decCorrect ) {
      correct = false ;
      value = 0.0 ;
      mCurVar.clear() ;
      return ;
    } // if()

    CheckReDefineVar() ;
    correct = true ;
  } // else
} // Parser::Funct_def_declar()

void Parser::Rest_of_declarators( bool &correct, float &value, string name, Type type ) {
  // [ '[' Constant ']' ]  { ',' Identifier [ '[' Constant ']' ] } ';'
  Type tokenType ;
  float tokenValue ;
  bool entryFirst = false ; 
  mScaner.PeekToken( tokenType, tokenValue ) ;  // 已經確定會是'[' 或是 ',' 或是 ';' 這三個token 
  Parameter first ;
  first.name = name ;
  first.type = type ;
  first.reference = false ;
  // cout << "Init: " << type << endl ;
  if ( tokenType != LEFT_MID_PAREN && tokenType != DOT && tokenType != SEMICOLON ) {
    // 上一層是 declaration 的話就還是要判斷token 因為無法確定 
    correct = false ;
    value = 0.0 ;
    mScaner.GetToken( tokenType, tokenValue ) ; // Get ERROR TOKEN
    ErrorHandle_UnExpectToken( tokenType ) ;
    return ;
  } // if()

  if ( tokenType == LEFT_MID_PAREN ) {
    entryFirst = true ;
    mScaner.GetToken( tokenType, tokenValue ) ; // Get LEFT_MID_PAREN
    mScaner.GetToken( tokenType, tokenValue ) ; // Get CONSTANT
    if ( tokenType != CONSTANT ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    first.array_size = tokenValue ;
    mScaner.GetToken( tokenType, tokenValue ) ;
    if ( tokenType != RIGHT_MID_PAREN ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if() 

    mCurVar.push_back( first ) ;
    mScaner.PeekToken( tokenType, tokenValue ) ; 
  } // if()
  
  while ( tokenType == DOT ) {
    mScaner.GetToken( tokenType, tokenValue ) ; // Get DOT
    if ( !entryFirst ) {
      first.array_size = 0 ;
      mCurVar.push_back( first ) ;
      entryFirst = true ;
    } // if()    

    first.type = type ;
    mScaner.GetToken( tokenType, tokenValue ) ;  // Get ID 
    if ( tokenType != ID ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    first.name = mScaner.GetCurToken() ;
    mScaner.PeekToken( tokenType, tokenValue ) ;
    if ( tokenType == LEFT_MID_PAREN ) {
      mScaner.GetToken( tokenType, tokenValue ) ; // Get LEFT_MID_PAERN
      mScaner.GetToken( tokenType, tokenValue ) ; // Get CONSTANT
      if ( tokenType != CONSTANT ) {
        correct = false ;
        value = 0.0 ;
        ErrorHandle_UnExpectToken( tokenType ) ;
        return ;
      } // if() 

      first.array_size = tokenValue ;
      mScaner.GetToken( tokenType, tokenValue ) ;
      if ( tokenType != RIGHT_MID_PAREN ) {
        correct = false ;
        value = 0.0 ;
        ErrorHandle_UnExpectToken( tokenType ) ;
        return ;
      } // if()
    } // if()
    else 
      first.array_size = 0 ;
    mCurVar.push_back( first ) ;
    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  if ( tokenType == SEMICOLON ) {
    if ( !entryFirst ) {
      first.array_size = 0 ;
      mCurVar.push_back( first ) ;
      entryFirst = true ;
    } // if()    
  
    correct = true ;
    value = 0.0 ;
    if ( cin.peek() == '\n' )
      mScaner.GetChar() ;
    return ;
  } // if()
  else {
    correct = false ;
    value = 0.0 ;
    ErrorHandle_UnExpectToken( tokenType ) ;
    return ;
  } // else

} // Parser::Rest_of_declarators()

void Parser::Formal_parameter_list( bool &correct, float &value ) {
  // type_specifier [ '&' ] Identifier [ '[' Constant ']' ] 
  // { ',' type_specifier [ '&' ] Identifier [ '[' Constant ']' ] }
  // 前一個token必定是左括號 
  Type tokenType ;
  float tokenValue ;
  Parameter temp ;
  mScaner.GetToken( tokenType, tokenValue ) ;
  if ( !Type_specifier( tokenType ) ) {
    correct = false ;
    value = 0.0 ;
    ErrorHandle_UnExpectToken( tokenType ) ;
    return ;
  } // if()
 
  temp.type = tokenType ;
  temp.reference = false ;
  mScaner.GetToken( tokenType, tokenValue ) ;
  if ( tokenType != BIT_AND && tokenType != ID ) {
    correct = false ;
    value = 0.0 ;
    ErrorHandle_UnExpectToken( tokenType ) ;
    return ;
  } // if() 

  if ( tokenType == BIT_AND ) {
    temp.reference = true ;
    mScaner.GetToken( tokenType, tokenValue ) ; 
  } // if()

  if ( tokenType == ID ) {
    temp.name = mScaner.GetCurToken() ;
  } // if() 
  else {
    correct = false ;
    value = 0.0 ;
    ErrorHandle_UnExpectToken( tokenType ) ;
    return ;
  } // else

  mScaner.PeekToken( tokenType, tokenValue ) ;
  temp.array_size = 0 ;
  if ( tokenType == LEFT_MID_PAREN ) {
    mScaner.GetToken( tokenType, tokenValue ) ; // Get LEFT_MID_PAERN
    mScaner.GetToken( tokenType, tokenValue ) ; // Get CONSTANT
    if ( tokenType != CONSTANT ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()
 
    temp.array_size = tokenValue ;
    mScaner.GetToken( tokenType, tokenValue ) ; // // Get RIGHT_MID_PAERN 
    if ( tokenType != RIGHT_MID_PAREN ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    mCurArg.push_back( temp ) ;
    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // if() 
  else 
    mCurArg.push_back( temp ) ;

  while ( tokenType == DOT ) {
    temp.array_size = 0 ;
    temp.reference = false ;
    mScaner.GetToken( tokenType, tokenValue ) ;  // Get Dot
    mScaner.GetToken( tokenType, tokenValue ) ;  // Get  Type_specifier()
    if ( !Type_specifier( tokenType ) ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()    
 
    temp.type = tokenType ;
    mScaner.GetToken( tokenType, tokenValue ) ; 
    if ( tokenType != BIT_AND && tokenType != ID ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if() 
 
    if ( tokenType == BIT_AND ) {
      temp.reference = true ;
      mScaner.GetToken( tokenType, tokenValue ) ; 
    } // if()
 
    if ( tokenType == ID ) {
      temp.name = mScaner.GetCurToken() ;
    } // if()
    else {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // else

    mScaner.PeekToken( tokenType, tokenValue ) ;
    if ( tokenType == LEFT_MID_PAREN ) {
      mScaner.GetToken( tokenType, tokenValue ) ; // Get LEFT_MID_PAERN
      mScaner.GetToken( tokenType, tokenValue ) ; // Get CONSTNAT
      if ( tokenType != CONSTANT ) {
        correct = false ;
        value = 0.0 ;
        ErrorHandle_UnExpectToken( tokenType ) ;
        return ;
      } // if()
       
      temp.array_size = tokenValue ;   
      mScaner.GetToken( tokenType, tokenValue ) ; // // Get RIGHT_MID_PAERN
      if ( tokenType != RIGHT_MID_PAREN ) {
        correct = false ;
        value = 0.0 ;
        ErrorHandle_UnExpectToken( tokenType ) ;
        return ;
      } // if()
    } // if()
    else 
      mScaner.PeekToken( tokenType, tokenValue ) ;
    mCurArg.push_back( temp ) ;
  } // while() 

  correct = true ;
  value = 0.0 ;
} // Parser::Formal_parameter_list()

void Parser::ErrorHandle_UnDefineID() {
  if ( mScaner.mCurCh == '\n' )
    mScaner.mNumOfLine-- ;
  cout << "Line " << mScaner.GetLine() << " : undefined identifier : \'" <<  mScaner.GetCurToken() ;
  cout << "\'" << endl ; 
  mScaner.ErrorSkip() ;
} // Parser::ErrorHandle_UnDefineID() 

bool Parser::FindID( string name ) {
  if ( name == "Done" || name == "cout" || name == "cin" || name == "ListAllVariables"
       || name == "ListAllFunctions" || name == "ListFunction" || name == "ListVariable" )
    return true ; 
  if ( mInFunctCp ) {
    for ( int i = 0 ; i < mCurArg.size() ; i++ ) {
      if ( mCurArg[i].name == name )
        return true ;
    } // for()

    for ( int i = 0 ; i < mCurVar.size() ; i++ ) {
      if ( mCurVar[i].name == name )
        return true ;
    } // for()
  } // if()  

  for ( int i = 0 ; i < mGlobalVar.size() ; i ++ ) 
    if ( mGlobalVar[i].name == name )
      return true ;
  for ( int i = 0 ; i < mGlobalFunct.size() ; i ++ ) 
    if ( mGlobalFunct[i].name == name )
      return true ;
  return false ;
} // Parser::FindID()

void Parser::Declaration( bool &correct, float &value ) {
  //     : type_specifier Identifier rest_of_declarators
  Type tokenType, varType ;
  float tokenValue, rest_of_decValue ;
  bool rest_of_decCorrect ;
  string varName ;
  mScaner.GetToken( tokenType, tokenValue ) ;
  if ( !Type_specifier( tokenType ) ) {
    correct = false ;
    ErrorHandle_UnExpectToken( tokenType ) ;
    return ;
  } // if() 

  varType = tokenType ;
  mScaner.GetToken( tokenType, tokenValue ) ;
  if ( tokenType != ID ) {
    correct = false ;
    ErrorHandle_UnExpectToken( tokenType ) ;
    return ;
  } // if() 
 
  varName = mScaner.GetCurToken() ;
  Rest_of_declarators( rest_of_decCorrect, rest_of_decValue, varName, varType ) ;
  if ( !rest_of_decCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  correct = true ;
  // mCurVar.clear() ;
} // Parser::Declaration()

void Parser::Statement( bool &correct, float &value ) {
  float tokenValue, expValue, cpstateValue ;
  bool expCorrect, cpstateCorrect, stateCorrect ;
  Type tokenType ;
  float stateValue ;
  mScaner.PeekToken( tokenType, tokenValue ) ;     
  if ( tokenType == SEMICOLON ) {
    mScaner.GetToken( tokenType, tokenValue ) ; //   Get SEMICOLON
    correct = true ;
    if ( mStat )
      if ( cin.peek() == '\n' )
        mScaner.GetChar() ;
    return ;  
  } // if()
  else if ( tokenType == RETURN ) {
    mScaner.GetToken( tokenType, tokenValue ) ; //   Get RETURN
    mScaner.PeekToken( tokenType, tokenValue ) ; 
    if ( tokenType == SEMICOLON ) {  // return ;
      mScaner.GetToken( tokenType, tokenValue ) ; //   Get SEMICOLON
      correct = true ;
      return ;
    } // if() 
  
    Expression( expCorrect, expValue ) ; 
    if ( !expCorrect ) {
      correct = false ;
      return ;   
    } // if()

    mScaner.GetToken( tokenType, tokenValue ) ; //   Get SEMICOLON
    if ( tokenType != SEMICOLON ) {
      correct = false ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if() 

    if ( mStat )
      if ( cin.peek() == '\n' )
        mScaner.GetChar() ;
    correct = true ;
  } // if()
  else if ( tokenType == IF ) {
    mScaner.GetToken( tokenType, tokenValue ) ;  //  Get IF ;
    mScaner.GetToken( tokenType, tokenValue ) ;  //  Get LEFT_PAREN
    if ( tokenType != LEFT_PAREN ) {
      correct = false ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    Expression( expCorrect, expValue ) ; 
    if ( !expCorrect ) {
      correct = false ;
      return ;   
    } // if()
   
    mScaner.GetToken( tokenType, tokenValue ) ;
    if ( tokenType != RIGHT_PAREN ) {
      correct = false ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    Statement( stateCorrect, stateValue ) ;
    if ( !stateCorrect ) {
      correct = false ;
      return ;  
    } // if()     

    mScaner.PeekToken( tokenType, tokenValue ) ;
    if ( tokenType != ELSE ) {
      correct = true ;
      return ;
    } // if()

    mScaner.GetToken( tokenType, tokenValue ) ; // Get ELSE
    Statement( stateCorrect, stateValue ) ;
    if ( !stateCorrect ) {
      correct = false ;
      return ;   
    } // if()
 
    correct = true ;
  } // if()
  else if ( tokenType == WHILE ) {
    mScaner.GetToken( tokenType, tokenValue ) ;  // Get WHILE
    mScaner.GetToken( tokenType, tokenValue ) ;  // Get LEFT_PAREN
    if ( tokenType != LEFT_PAREN ) {
      correct = false ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    Expression( expCorrect, expValue ) ; 
    if ( !expCorrect ) {
      correct = false ;
      return ;   
    } // if()
   
    mScaner.GetToken( tokenType, tokenValue ) ;
    if ( tokenType != RIGHT_PAREN ) {
      correct = false ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    Statement( stateCorrect, stateValue ) ;
    if ( !stateCorrect ) {
      correct = false ;
      return ;  
    } // if() 

    correct = true ;
  } // if()
  else if ( tokenType == DO ) {
    mScaner.GetToken( tokenType, tokenValue ) ;  // Get DO
    Statement( stateCorrect, stateValue ) ;
    if ( !stateCorrect ) {
      correct = false ;
      return ;  
    } // if() 

    mScaner.GetToken( tokenType, tokenValue ) ;  // Get WHILE
    if ( tokenType != WHILE ) {
      correct = false ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    mScaner.GetToken( tokenType, tokenValue ) ;  // Get LEFT_PAREN 
    if ( tokenType != LEFT_PAREN ) {
      correct = false ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    Expression( expCorrect, expValue ) ; 
    if ( !expCorrect ) {
      correct = false ;
      return ;   
    } // if()

    mScaner.GetToken( tokenType, tokenValue ) ;  // Get RIGHT_PAREN 
    if ( tokenType != RIGHT_PAREN ) {
      correct = false ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    mScaner.GetToken( tokenType, tokenValue ) ;  // Get SEMICOLON 
    if ( tokenType != SEMICOLON ) {
      correct = false ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    if ( mStat )
      if ( cin.peek() == '\n' )
        mScaner.GetChar() ;
    correct = true ;
  } // if()
  else if ( tokenType == LEFT_BIG_PAREN ) {   // compound_statement
    mInFunctCp = true ; 
    Compound_statement( cpstateCorrect, cpstateValue ) ;
    mInFunctCp = false ; 
    // cout << "Test: " <<mCurVar.size() << endl ; 
    mCurVar.clear() ;
    // cout << mCurVar[0].name << endl ; 
    if ( !cpstateCorrect ) {
      correct = false ;
      return ;   
    } // if()

    correct = true ;
  } // if()
  else {   // Expression
    Expression( expCorrect, expValue ) ; 
    if ( !expCorrect ) {
      correct = false ;
      return ;   
    } // if()

    
    mScaner.GetToken( tokenType, tokenValue ) ;
    if ( tokenType != SEMICOLON ) {
      correct = false ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    if ( cin.peek() == '\n' )
      cin.get( mScaner.mCurCh ) ; 
    // run ready fun
    if ( mFunCallName == "ListAllFunctions" && mFuncCallArg.size() == 0 ) {
      ListAllFunct() ;
    } // if()
    else if ( mFunCallName == "ListAllVariables" && mFuncCallArg.size() == 0 ) {
      ListAllVar() ;
    } // if()
    else if ( mFunCallName == "ListVariable" ) {
      ListVar() ;
    } // if()
    else if ( mFunCallName == "ListFunction" ) {
      ListFunct() ;
    } // if()

    mFunCallName = "" ;
    mFuncCallArg.clear() ;
    correct = true ;
  } // else
} // Parser::Statement()

void Parser::Expression( bool &correct, float &value ) {
  bool bExpCorrect ;
  float bExpValue, tokenValue ;
  Type tokenType ;  
  Basic_expression( bExpCorrect, bExpValue ) ;
  if ( !bExpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == DOT ) {
    mScaner.GetToken( tokenType, tokenValue ) ; // Get DOT 
    Basic_expression( bExpCorrect, bExpValue ) ;
    if ( !bExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  correct = true ;
  value = bExpValue ;
} // Parser::Expression()

bool Parser::IsSign( Type type ) {
  if ( type != MINUS && type != PLUS && type != NOT )
    return false ;
  return true ;
} // Parser::IsSign()

void Parser::Basic_expression( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, romceRomloeValue, expValue ;
  bool romceRomloeCorrect, expCorrect, iDstartBexpCorrect ;
  bool pMIDstartBexpCorrect ;
  float iDstartBexpValue, pMIDstartBexpValue ;
  mScaner.GetToken( tokenType, tokenValue ) ;
  if ( tokenType == ID ) {
    if ( !FindID( mScaner.GetCurToken() ) ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnDefineID() ;
      return ;  
    } // if()
    
    // cout << mIsfuncCallArg << ": " <<  scaner.GetCurToken() << endl ;
    if ( mIsfuncCallArg ) {
      ; // mFuncCallArg.push_back( mScaner.GetCurToken() ) ;
      // cout << mScaner.GetCurToken() << endl ; // mFuncCallArg.push_back( scaner.GetCurToken() ) ;
    } // if()

    Rest_ID_started_basic_exp( iDstartBexpCorrect, iDstartBexpValue, mScaner.GetCurToken() ) ;
    if ( !iDstartBexpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if() 

    correct = true ;
    value = iDstartBexpValue ;
  } // if()
  else if ( tokenType == PP || tokenType == MM ) {
    mScaner.GetToken( tokenType, tokenValue ) ; 
    if ( tokenType != ID ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    // CheckID Define() ; 
    PPMM_ID_started_basic_exp( pMIDstartBexpCorrect, pMIDstartBexpValue ) ; 
    if ( !pMIDstartBexpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    correct = true ;
    value = pMIDstartBexpValue ;
  } // if()
  else if ( IsSign( tokenType ) ) {
    bool sign_unaryExpCorrect ; 
    float sign_unaryExpValue ; 
    mScaner.PeekToken( tokenType, tokenValue ) ; 
    while ( IsSign( tokenType ) ) {
      mScaner.GetToken( tokenType, tokenValue ) ; 
      mScaner.PeekToken( tokenType, tokenValue ) ; 
    } // while()

    Signed_unary_exp( sign_unaryExpCorrect, sign_unaryExpValue ) ;
    if ( !sign_unaryExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    Romce_and_romloe( romceRomloeCorrect, romceRomloeValue ) ;
    if ( !romceRomloeCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    correct = true ;
    value = romceRomloeValue ;
  } // if()
  else if ( tokenType == CONSTANT ) {
    mFuncCallArg.push_back( mScaner.GetCurToken() ) ;
    Romce_and_romloe( romceRomloeCorrect, romceRomloeValue ) ;
    if ( !romceRomloeCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    correct = true ;
    value = romceRomloeValue ;
  } // if()
  else if ( tokenType == LEFT_PAREN ) {
    Expression( expCorrect, expValue ) ;
    if ( !expCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.GetToken( tokenType, tokenValue ) ;
    if ( tokenType != RIGHT_PAREN ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    Romce_and_romloe( romceRomloeCorrect, romceRomloeValue ) ;
    if ( !romceRomloeCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    correct = true ;
    value = romceRomloeValue ;
  } // if()
  else {
    correct = false ;
    value = 0.0 ;
    ErrorHandle_UnExpectToken( tokenType ) ;
    return ;
  } // else
} // Parser::Basic_expression()

bool Parser::IsAssign_operator( Type type ) {
  if ( type == TE || type == RE || type == DE || type == PE || type == ME || type == ASSIGN ) 
    return true ;
  return false ;
} // Parser::IsAssign_operator()

void Parser::Rest_ID_started_basic_exp( bool &correct, float &value, string name ) {
  Type tokenType ;
  float tokenValue, expValue, paraValue ;
  float romceRomloeValue, bExpValue ;
  bool bExpCorrect ;
  bool expCorrect, paraCorrect, romceRomloeCorrect ;
  mScaner.PeekToken( tokenType, tokenValue ) ;
  if ( tokenType == LEFT_MID_PAREN ) {
    mScaner.GetToken( tokenType, tokenValue ) ; // Get LEFT_MID_PAREN 
    Expression( expCorrect, expValue ) ;
    if ( !expCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if() 

    mScaner.GetToken( tokenType, tokenValue ) ; // Get RIGHT_MID_PAREN
    if ( tokenType != RIGHT_MID_PAREN ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
    if ( tokenType == PP || tokenType == MM ) {
      mScaner.GetToken( tokenType, tokenValue ) ; // Get PP OR MM 
      Romce_and_romloe( romceRomloeCorrect, romceRomloeValue ) ;
      if ( !romceRomloeCorrect ) {
        correct = false ;
        value = 0.0 ;
        return ;
      } // if()
    
      correct = true ;
      value = romceRomloeValue +1 ;  // or -1
    } // if()
    else if ( IsAssign_operator( tokenType ) ) {
      mScaner.GetToken( tokenType, tokenValue ) ; // Get Assign_operator
      Basic_expression( bExpCorrect, bExpValue ) ;
      if ( !bExpCorrect ) {
        correct = false ;
        value = 0.0 ;
        return ;
      } // if()

      correct = true ;
      value = bExpValue ;
    } // if()
    else {
      Romce_and_romloe( romceRomloeCorrect, romceRomloeValue ) ;
      if ( !romceRomloeCorrect ) {
        correct = false ;
        value = 0.0 ;
        return ;
      } // if()
    
      correct = true ;
      value = romceRomloeValue +1 ;  // or -1
    } // else 
  } // if()
  else if ( IsAssign_operator( tokenType ) ) {
    mScaner.GetToken( tokenType, tokenValue ) ; //  Get  Assign_operator
    Basic_expression( bExpCorrect, bExpValue ) ;
    if ( !bExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    correct = true ;
    value = bExpValue ;
  } // if()
  else if ( tokenType == PP || tokenType == MM ) {
    mScaner.GetToken( tokenType, tokenValue ) ; //  Get  PP OR MM
    Romce_and_romloe( romceRomloeCorrect, romceRomloeValue ) ;
    if ( !romceRomloeCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()
    
    correct = true ;
    value = romceRomloeValue +1 ;  // or -1
  } // if()
  else if ( tokenType == LEFT_PAREN ) {  // maybe is function call 
    mFunCallName = name ;
    mScaner.GetToken( tokenType, tokenValue ) ; //  Get  LEFT_PAREN
    mScaner.PeekToken( tokenType, tokenValue ) ;
    if ( tokenType != RIGHT_PAREN ) {       
      mIsfuncCallArg = true ;
      Actual_parameter_list( paraCorrect, paraValue ) ;
      mIsfuncCallArg = false ;
      if ( !paraCorrect ) {
        correct = false ;
        value = 0.0 ;
        return ;
      } // if()

      // if paraCorrect true  can push fun name and fun arg 
      mScaner.GetToken( tokenType, tokenValue ) ;
      if ( tokenType != RIGHT_PAREN ) {
        correct = false ;
        value = 0.0 ;
        ErrorHandle_UnExpectToken( tokenType ) ;
        return ;
      } // if()
    } // if() 
    else {  // function call no arg 
      mScaner.GetToken( tokenType, tokenValue ) ; // Get  RIGHT_PAREN
      if ( name == "Done" )
        mIsDone = true ;
    } // else

    Romce_and_romloe( romceRomloeCorrect, romceRomloeValue ) ;
    if ( !romceRomloeCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()
    
    correct = true ;
    value = romceRomloeValue ;
  } // if()
  else {
    Romce_and_romloe( romceRomloeCorrect, romceRomloeValue ) ;
    if ( !romceRomloeCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()
    
    correct = true ;
    value = romceRomloeValue ;
  } // else
} // Parser::Rest_ID_started_basic_exp()

void Parser::PPMM_ID_started_basic_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, expValue, romceRomloeValue ;
  bool expCorrect, romceRomloeCorrect ;
  mScaner.PeekToken( tokenType, tokenValue ) ;
  if ( tokenType == LEFT_MID_PAREN ) {
    mScaner.GetToken( tokenType, tokenValue ) ;
    Expression( expCorrect, expValue ) ;
    if ( !expCorrect ) {
      correct = false ; 
      value = 0.0 ; 
      return ;
    } // if()

    mScaner.GetToken( tokenType, tokenValue ) ;
    if ( tokenType != RIGHT_PAREN ) {
      correct = false ; 
      value = 0.0 ; 
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if() 
  } // if()

  Romce_and_romloe( romceRomloeCorrect, romceRomloeValue ) ;
  if ( !romceRomloeCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  correct = true ;
  value = romceRomloeValue ;
} // Parser::PPMM_ID_started_basic_exp()

void Parser::Actual_parameter_list( bool &correct, float &value ) {
  bool bExpCorrect ;
  float bExpValue, tokenValue ;
  Type tokenType ;  
  Basic_expression( bExpCorrect, bExpValue ) ;
  if ( !bExpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == DOT ) {
    mScaner.GetToken( tokenType, tokenValue ) ; // Get DOT 
    Basic_expression( bExpCorrect, bExpValue ) ;
    if ( !bExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  correct = true ;
  value = bExpValue ;  
} // Parser::Actual_parameter_list()

void Parser::Romce_and_romloe( bool &correct, float &value ) {
  bool restLogicORexpCorrect, bExpCorrect ;
  float restLogicORexpValue, tokenValue, bExpValue ;
  Type tokenType ;
  Rest_logical_OR_exp( restLogicORexpCorrect, restLogicORexpValue ) ;
  if ( !restLogicORexpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()
  
  mScaner.PeekToken( tokenType, tokenValue ) ;
  if ( tokenType != QUESTION ) {
    correct = true ;
    value = restLogicORexpValue ;
    return ;
  } // if()

  mScaner.GetToken( tokenType, tokenValue ) ; // Get QUESTION
  Basic_expression( bExpCorrect, bExpValue ) ;
  if ( !bExpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.GetToken( tokenType, tokenValue ) ; 
  if ( tokenType != COLON ) {
    correct = false ; 
    value = 0.0 ;
    return ;
  } // if()

  Basic_expression( bExpCorrect, bExpValue ) ;
  if ( !bExpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  correct = true ;
  value = bExpValue ;
} // Parser::Romce_and_romloe()

void Parser::Rest_logical_OR_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, restLogicANDexpValue, logicANDexpValue ;
  bool restLogicANDexpCorrect, logicANDexpCorrect ;
  Rest_logical_AND_exp( restLogicANDexpCorrect, restLogicANDexpValue ) ;
  if ( !restLogicANDexpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == OR ) {
    mScaner.GetToken( tokenType, tokenValue ) ; // Get OR
    Logical_AND_exp( logicANDexpCorrect, logicANDexpValue ) ; 
    if ( !logicANDexpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    value = logicANDexpValue ;
    mScaner.PeekToken( tokenType, tokenValue ) ; 
  } // while()

  correct = true ;
  value = logicANDexpValue ;
} // Parser::Rest_logical_OR_exp()

void Parser::Logical_AND_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, bitORexpValue  ;
  bool bitORexpCorrect ;
  Bit_OR_exp( bitORexpCorrect, bitORexpValue ) ;
  if ( !bitORexpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == AND ) {
    mScaner.GetToken( tokenType, tokenValue ) ; // Get AND
    Bit_OR_exp( bitORexpCorrect, bitORexpValue ) ;
    if ( !bitORexpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  correct = true ;
  value = bitORexpValue ;
} // Parser::Logical_AND_exp()

void Parser::Rest_logical_AND_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, bitORexpValue, restBitORexpValue  ;
  bool bitORexpCorrect, restBitORexpCorrect ;
  Rest_bit_OR_exp( restBitORexpCorrect, restBitORexpValue ) ;
  if ( !restBitORexpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == AND ) {
    mScaner.GetToken( tokenType, tokenValue ) ; // Get AND
    Bit_OR_exp( bitORexpCorrect, bitORexpValue ) ;
    if ( !bitORexpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  correct = true ;
  value = bitORexpValue ;
} // Parser::Rest_logical_AND_exp()

void Parser::Bit_OR_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, bitExORexpValue ;
  bool bitExORexpCorrect ;
  Bit_ex_OR_exp( bitExORexpCorrect, bitExORexpValue ) ;
  if ( !bitExORexpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ; 
  while ( tokenType == BIT_OR ) {
    mScaner.GetToken( tokenType, tokenValue ) ; // Get BIT_OR
    Bit_ex_OR_exp( bitExORexpCorrect, bitExORexpValue ) ;
    if ( !bitExORexpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()
  
    mScaner.PeekToken( tokenType, tokenValue ) ; 
  } // while()

  correct = true ;
  value = bitExORexpValue ;
} // Parser::Bit_OR_exp()

void Parser::Rest_bit_OR_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, restBitExORexpValue, bitExORexpValue ;
  bool restBitExORexpCorrect, bitExORexpCorrect ;
  Rest_bit_ex_OR_exp( restBitExORexpCorrect, restBitExORexpValue ) ; 
  if ( !restBitExORexpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == BIT_OR ) {
    mScaner.GetToken( tokenType, tokenValue ) ;
    Bit_ex_OR_exp( bitExORexpCorrect, bitExORexpValue ) ;
    if ( !bitExORexpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()
  
  correct = true ;
  value = bitExORexpValue ;
} // Parser::Rest_bit_OR_exp()

void Parser::Bit_ex_OR_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, bitANDexpValue ;
  bool bitANDexpCorrect ;
  Bit_AND_exp( bitANDexpCorrect, bitANDexpValue ) ; 
  if ( !bitANDexpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;  
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == EX_OR ) {
    mScaner.GetToken( tokenType, tokenValue ) ;
    Bit_AND_exp( bitANDexpCorrect, bitANDexpValue ) ; 
    if ( !bitANDexpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;  
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  correct = true ;
  value = bitANDexpValue ;
} // Parser::Bit_ex_OR_exp()

void Parser::Rest_bit_ex_OR_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, restBitANDexpValue, bitANDexpValue;
  bool restBitANDexpCorrect, bitANDexpCorrect ;
  Rest_bit_AND_exp( restBitANDexpCorrect, restBitANDexpValue ) ;
  if ( !restBitANDexpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == EX_OR ) {
    mScaner.GetToken( tokenType, tokenValue ) ;
    Bit_AND_exp( bitANDexpCorrect, bitANDexpValue ) ;
    if ( !bitANDexpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  correct = true ;
  value = bitANDexpValue ;
} // Parser::Rest_bit_ex_OR_exp()

void Parser::Bit_AND_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, equalExpValue ;
  bool equalExpCorrect ;
  Equality_exp( equalExpCorrect, equalExpValue ) ;
  if ( !equalExpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == BIT_AND ) {
    mScaner.GetToken( tokenType, tokenValue ) ;
    Equality_exp( equalExpCorrect, equalExpValue ) ;
    if ( !equalExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  correct = true ;
  value = equalExpValue ;
} // Parser::Bit_AND_exp()

void Parser::Rest_bit_AND_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, equalExpValue, restEqualExpValue ;
  bool equalExpCorrect, restEqualExpCorrect ;
  Rest_Equality_exp( restEqualExpCorrect, restEqualExpValue ) ;
  if ( !restEqualExpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == BIT_AND ) {
    mScaner.GetToken( tokenType, tokenValue ) ;
    Equality_exp( equalExpCorrect, equalExpValue ) ;
    if ( !equalExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  correct = true ;
  value = equalExpValue ;
} // Parser::Rest_bit_AND_exp()

void Parser::Equality_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, relationExpValue ;
  bool relationExpCorrect ;
  Relational_exp( relationExpCorrect, relationExpValue ) ;
  if ( !relationExpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == EQ || tokenType == NEQ ) {
    mScaner.GetToken( tokenType, tokenValue ) ;
    Relational_exp( relationExpCorrect, relationExpValue ) ;
    if ( !relationExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  correct = true ;
  value = relationExpValue ;
} // Parser::Equality_exp()

void Parser::Rest_Equality_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, relationExpValue, restRelationExpValue ;
  bool relationExpCorrect, restRelationExpCorrect ;
  Rest_relational_exp( restRelationExpCorrect, restRelationExpValue ) ;
  if ( !restRelationExpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == EQ || tokenType == NEQ ) {
    mScaner.GetToken( tokenType, tokenValue ) ;
    Relational_exp( relationExpCorrect, relationExpValue ) ;
    if ( !relationExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  correct = true ;
  value = relationExpValue ;
} // Parser::Rest_Equality_exp()

void Parser::Relational_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, shiftExpValue ;
  bool shiftExpCorrect ;
  Shift_exp( shiftExpCorrect, shiftExpValue ) ;
  if ( !shiftExpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == LE || tokenType == GE || tokenType == SMALL || tokenType == BIG ) {
    mScaner.GetToken( tokenType, tokenValue ) ;
    Shift_exp( shiftExpCorrect, shiftExpValue ) ;
    if ( !shiftExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  correct = true ;
  value = shiftExpValue ;
} // Parser::Relational_exp()

void Parser::Rest_relational_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, restShiftExpValue, shiftExpValue ;
  bool restShiftExpCorrect, shiftExpCorrect ;
  Rest_shift_exp( restShiftExpCorrect, restShiftExpValue ) ;
  if ( !restShiftExpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == LE || tokenType == GE || tokenType == SMALL || tokenType == BIG ) {
    mScaner.GetToken( tokenType, tokenValue ) ;
    Shift_exp( shiftExpCorrect, shiftExpValue ) ;
    if ( !shiftExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  correct = true ;
  value = shiftExpValue ;
} // Parser::Rest_relational_exp()

void Parser::Shift_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, additiveExpValue ;
  bool additiveExpCorrect ;
  Additive_exp( additiveExpCorrect, additiveExpValue ) ;
  if ( !additiveExpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == LS || tokenType == RS ) {
    mScaner.GetToken( tokenType, tokenValue ) ;
    Additive_exp( additiveExpCorrect, additiveExpValue ) ;
    if ( !additiveExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  correct = true ;
  value = additiveExpValue ;
} // Parser::Shift_exp()

void Parser::Rest_shift_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, additiveExpValue, restAdditiveExpValue ;
  bool additiveExpCorrect, restAdditiveExpCorrect ;
  Rest_additive_exp( restAdditiveExpCorrect, restAdditiveExpValue ) ;
  if ( !restAdditiveExpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == LS || tokenType == RS ) {
    mScaner.GetToken( tokenType, tokenValue ) ;
    Additive_exp( additiveExpCorrect, additiveExpValue ) ;
    if ( !additiveExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  correct = true ;
  value = additiveExpValue ;
} // Parser::Rest_shift_exp()

void Parser::Additive_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, multExpValue ;
  bool multExpCorrect ; 
  Mult_exp( multExpCorrect, multExpValue ) ;
  if ( !multExpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if() 

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == PLUS || tokenType == MINUS ) {
    mScaner.GetToken( tokenType, tokenValue ) ;
    Mult_exp( multExpCorrect, multExpValue ) ;
    if ( !multExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  correct = true ;
  value = multExpValue ;
} // Parser::Additive_exp()
 
void Parser::Rest_additive_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, multExpValue, restMultExpValue ;
  bool multExpCorrect, restMultExpCorrect ; 
  Rest_mult_exp( restMultExpCorrect, restMultExpValue ) ;
  if ( !restMultExpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if() 

  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == PLUS || tokenType == MINUS ) {
    mScaner.GetToken( tokenType, tokenValue ) ;
    Mult_exp( multExpCorrect, multExpValue ) ;
    if ( !multExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()

  correct = true ;
  value = multExpValue ;
} // Parser::Rest_additive_exp()

void Parser::Mult_exp( bool &correct, float &value ) {
  bool unaryExpCorrect, restMultExpCorrect ;
  float  unaryExpValue, restMultExpValue ;
  Unary_exp( unaryExpCorrect, unaryExpValue ) ;
  if ( !unaryExpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  Rest_mult_exp( restMultExpCorrect, restMultExpValue ) ;
  if ( !restMultExpCorrect ) {
    correct = false ;
    value = 0.0 ;
    return ;
  } // if()

  correct = true ;
  value = unaryExpValue ;
} // Parser::Mult_exp()

void Parser::Rest_mult_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, unaryExpValue = 0.0 ;
  bool unaryExpCorrect ;
  mScaner.PeekToken( tokenType, tokenValue ) ;
  while ( tokenType == MULTIPLICATION || tokenType == DIVISION || tokenType == MOD ) {
    mScaner.GetToken( tokenType, tokenValue ) ;
    Unary_exp( unaryExpCorrect, unaryExpValue ) ;
    if ( !unaryExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ;
  } // while()
  
  correct = true ;
  value = unaryExpValue ;
} // Parser::Rest_mult_exp() 

void Parser::Unary_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, signedExpValue, unsignedExpValue ;
  bool signedExpCorrect, unsignedExpCorrect, expCorrect ;
  float expValue ;
  mScaner.PeekToken( tokenType, tokenValue ) ;
  if ( tokenType == PP || tokenType == MM ) {
    mScaner.GetToken( tokenType, tokenValue ) ;  // Get PP or MM 
    mScaner.GetToken( tokenType, tokenValue ) ;  // Get ID
    if ( tokenType != ID ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if() 

    if ( !FindID( mScaner.GetCurToken() ) ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnDefineID() ;
      return ;  
    } // if()

    mScaner.PeekToken( tokenType, tokenValue ) ; 
    if ( tokenType == LEFT_MID_PAREN ) {
      mScaner.GetToken( tokenType, tokenValue ) ;  // Get LEFT_MID_PAREN
      Expression( expCorrect, expValue ) ;
      if ( !expCorrect ) {
        correct = false ;
        value = 0.0 ;
        return ;
      } // if()

      mScaner.GetToken( tokenType, tokenValue ) ;  // Get RIGHT_MID_PAREN
      if ( tokenType != RIGHT_MID_PAREN ) {
        correct = false ;
        value = 0.0 ;
        ErrorHandle_UnExpectToken( tokenType ) ;
        return ;
      } // if()

      correct = true ;
      value = expValue ;
      return ;
    } // if()

    correct = true ;
    // value = IDVALUE ;
  } // if()
  else if ( IsSign( tokenType ) ) {
    mScaner.GetToken( tokenType, tokenValue ) ;  // Get Sign 
    mScaner.PeekToken( tokenType, tokenValue ) ;  // Get Sign
    while ( IsSign( tokenType ) ) {
      mScaner.GetToken( tokenType, tokenValue ) ;  // Get Sign 
      mScaner.PeekToken( tokenType, tokenValue ) ;  // Get Sign
    } // while()

    Signed_unary_exp( signedExpCorrect, signedExpValue ) ;
    if ( !signedExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ; 
    } // if() 

    correct = true ;
    value = signedExpValue ;
  } // if()
  else {
    Unsigned_unary_exp( unsignedExpCorrect, unsignedExpValue ) ;
    if ( !unsignedExpCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ; 
    } // if() 

    correct = true ;
    value = unsignedExpValue ;
  } // else
} // Parser::Unary_exp() 

void Parser::Signed_unary_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, expValue, paraValue ;
  bool expCorrect, paraCorrect ;
  mScaner.GetToken( tokenType, tokenValue ) ;
  if ( tokenType != CONSTANT && tokenType != ID && tokenType != LEFT_PAREN ) {
    correct = false ;
    value = 0.0 ;
    ErrorHandle_UnExpectToken( tokenType ) ;
    return ;
  } // if()
  
  if ( tokenType == CONSTANT ) {
    correct = true ;
    value = tokenValue ;
    return ;
  } // if()
  else if ( tokenType == ID ) {     
    if ( !FindID( mScaner.GetCurToken() ) ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnDefineID() ;
      return ;  
    } // if()
 
    mScaner.PeekToken( tokenType, tokenValue ) ;
    if ( tokenType == LEFT_PAREN ) {
      mScaner.GetToken( tokenType, tokenValue ) ; // Get LEFT_PAREN
      mScaner.PeekToken( tokenType, tokenValue ) ;
      if ( tokenType == RIGHT_PAREN ) {
        mScaner.GetToken( tokenType, tokenValue ) ; // Get RIGHT_PAREN
        correct = true ;
        // value = IDvalue ;
        return ;
      } // if()

      Actual_parameter_list( paraCorrect, paraValue ) ;
      if ( !paraCorrect ) {
        correct = false ;
        value = 0.0 ;
        return ;
      } // if()

      mScaner.GetToken( tokenType, tokenValue ) ;
      if ( tokenType != RIGHT_PAREN ) {
        correct = false ;
        value = 0.0 ;
        ErrorHandle_UnExpectToken( tokenType ) ; 
        return ;
      } // if()
   
      correct = true ;
      // value = IDVALUE ;
      return ; 
    } // if()
    else if ( tokenType == LEFT_MID_PAREN ) {
      mScaner.GetToken( tokenType, tokenValue ) ; // Get LEFT_MID_PAREN
      Expression( expCorrect, expValue ) ;
      if ( !expCorrect ) {
        correct = false ;
        value = 0.0 ;
        return ;
      } // if()

      mScaner.GetToken( tokenType, tokenValue ) ; // Get RIGHT_MID_PAREN
      if ( tokenType != RIGHT_MID_PAREN ) {
        correct = false ;
        value = 0.0 ;
        ErrorHandle_UnExpectToken( tokenType ) ;
        return ;
      } // if()

      correct = true ;
      value = expValue ;
    } // if() 
    else {
      correct = true ;
      // value = IDVALUE ;
    } // else
  } // if()
  else {  // if ( tokenType == LEFT_PAREN)
    Expression( expCorrect, expValue ) ;
    if ( !expCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.GetToken( tokenType, tokenValue ) ;
    if ( tokenType != RIGHT_MID_PAREN ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    correct = true ;
    value = expValue ;
  } // else
} // Parser::Signed_unary_exp()

void Parser::Unsigned_unary_exp( bool &correct, float &value ) {
  Type tokenType ;
  float tokenValue, expValue, paraValue ;
  bool expCorrect, paraCorrect ;
  mScaner.GetToken( tokenType, tokenValue ) ;
  if ( tokenType != CONSTANT && tokenType != ID && tokenType != LEFT_PAREN ) {
    correct = false ;
    value = 0.0 ;
    ErrorHandle_UnExpectToken( tokenType ) ;
    return ;
  } // if()
  
  if ( tokenType == CONSTANT ) {
    correct = true ;
    value = tokenValue ;
    return ;
  } // if()
  else if ( tokenType == LEFT_PAREN ) {
    Expression( expCorrect, expValue ) ;
    if ( !expCorrect ) {
      correct = false ;
      value = 0.0 ;
      return ;
    } // if()

    mScaner.GetToken( tokenType, tokenValue ) ;
    if ( tokenType != RIGHT_PAREN ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnExpectToken( tokenType ) ;
      return ;
    } // if()

    correct = true ;
    value = expValue ;
  } // if()
  else {  // tokenType == ID // 目前TOKEN是ID 
    if ( !FindID( mScaner.GetCurToken() ) ) {
      correct = false ;
      value = 0.0 ;
      ErrorHandle_UnDefineID() ;
      return ;  
    } // if()
    
    mScaner.PeekToken( tokenType, tokenValue ) ;
    if ( tokenType != LEFT_PAREN && tokenType != LEFT_MID_PAREN && tokenType != PP
         && tokenType != MM ) {
      correct = true ;
      // VALUE = idvalue ;
      return ;
    } // if()

    if ( tokenType == LEFT_PAREN ) {
      mScaner.GetToken( tokenType, tokenValue ) ; // Get LEFT_PAREN
      mScaner.PeekToken( tokenType, tokenValue ) ; 
      if ( tokenType == RIGHT_PAREN ) {
        mScaner.GetToken( tokenType, tokenValue ) ; // Get RIGHT_PAREN
        correct = true ;
        // value = idvalue ;
        return ;
      } // if()

      Actual_parameter_list( paraCorrect, paraValue ) ;
      if ( !paraCorrect ) {
        correct = false ;
        value = 0.0 ;
        return ;
      } // if()

      mScaner.GetToken( tokenType, tokenValue ) ;  // Get RIGHT_PAREN
      if ( tokenType != RIGHT_PAREN ) { 
        correct = false ;
        value = 0.0 ;
        ErrorHandle_UnExpectToken( tokenType ) ;
        return ;
      } // if() 

      correct = true ;
      value = paraValue ;
    } // if()
    else if ( tokenType == LEFT_MID_PAREN ) {
      mScaner.GetToken( tokenType, tokenValue ) ; // Get LEFT_MID_PAREN
      Expression( expCorrect, expValue ) ;
      if ( !expCorrect ) {
        correct = false ;
        value = 0.0 ;
        return ;
      } // if()

      mScaner.GetToken( tokenType, tokenValue ) ; // Get RIGHT_MID_PAREN
      if ( tokenType != RIGHT_MID_PAREN ) { 
        correct = false ;
        value = 0.0 ;
        ErrorHandle_UnExpectToken( tokenType ) ;
        return ;
      } // if() 

      mScaner.PeekToken( tokenType, tokenValue ) ; 
      if ( tokenType == PP || tokenType == MM ) {
        mScaner.GetToken( tokenType, tokenValue ) ; // Get PP OR MM
        correct = true ;
        value = expValue +1 ; // or -1 
        return ;
      } // if()

      correct = true ;
      value = expValue +1 ; // or -1 
    } // if()
    else if ( tokenType == PP || tokenType == MM ) {
      mScaner.GetToken( tokenType, tokenValue ) ; // Get PP OR MM
      correct = true ;
      // value = idvalue +1 ; // or -1 
    } // if()
  } // else
} // Parser::Unsigned_unary_exp()

void Parser::ListAllVar() {
  Parameter temp ;
  for ( int pass = 1; pass < mGlobalVar.size() ; ++pass ) 
    for ( int index = 0; index < mGlobalVar.size() - pass ; index++ ) 
      if ( mGlobalVar[index + 1].name < mGlobalVar[index].name ) { 
        temp.array_size = mGlobalVar[index + 1].array_size ;
        temp.name = mGlobalVar[index + 1].name ;
        temp.reference = mGlobalVar[index + 1].reference ;
        temp.type = mGlobalVar[index + 1].type ;
        mGlobalVar[index + 1].array_size = mGlobalVar[index].array_size ;
        mGlobalVar[index + 1].name = mGlobalVar[index].name ;
        mGlobalVar[index + 1].reference = mGlobalVar[index].reference ;
        mGlobalVar[index + 1].type = mGlobalVar[index].type ;
        mGlobalVar[index].array_size = temp.array_size ;
        mGlobalVar[index].name = temp.name ;
        mGlobalVar[index].reference = temp.reference ;
        mGlobalVar[index].type = temp.type ;
      } // if() 

  for ( int i = 0 ; i < mGlobalVar.size() ; i++ )
    cout << mGlobalVar[i].name << endl ; 
} // Parser::ListAllVar()

void Parser::ListAllFunct() {
  FunctTAB temp ;
  for ( int pass = 1; pass < mGlobalFunct.size() ; ++pass ) 
    for ( int index = 0; index < mGlobalFunct.size() - pass ; index++ ) 
      if ( mGlobalFunct[index + 1].name < mGlobalFunct[index].name ) { 
        temp.argument.assign( mGlobalFunct[index + 1].argument.begin(),
        mGlobalFunct[index + 1].argument.end() ) ; 
        temp.name = mGlobalFunct[index + 1].name ;
        temp.cpStat.assign( mGlobalFunct[index + 1].cpStat.begin(), 
        mGlobalFunct[index + 1].cpStat.end() ) ; 
        temp.type = mGlobalFunct[index + 1].type ;
        mGlobalFunct[index + 1].argument.assign( mGlobalFunct[index].argument.begin(),
        mGlobalFunct[index].argument.end() ) ;
        mGlobalFunct[index + 1].name = mGlobalFunct[index].name ;
        mGlobalFunct[index + 1].cpStat.assign( mGlobalFunct[index].cpStat.begin(), 
        mGlobalFunct[index].cpStat.end() ) ;
        mGlobalFunct[index + 1].type = mGlobalFunct[index].type ;
        mGlobalFunct[index].cpStat.assign( temp.cpStat.begin(), temp.cpStat.end() ) ;
        mGlobalFunct[index].name = temp.name ;
        mGlobalFunct[index].argument.assign( temp.argument.begin(), temp.argument.end() ) ;
        mGlobalFunct[index].type = temp.type 
        ; // swap( mGlobalFunct[index + 1], mGlobalFunct[index] ) ;
      } // if() 

  for ( int i = 0 ; i < mGlobalFunct.size() ; i++ )
    cout << mGlobalFunct[i].name << "()" << endl ; 
} // Parser::ListAllFunct()

void Parser::ListVar() {
  Parameter temp ;
  for ( int pass = 1; pass < mGlobalVar.size() ; ++pass ) 
    for ( int index = 0; index < mGlobalVar.size() - pass ; index++ ) 
      if ( mGlobalVar[index + 1].name < mGlobalVar[index].name ) { 
        temp.array_size = mGlobalVar[index + 1].array_size ;
        temp.name = mGlobalVar[index + 1].name ;
        temp.reference = mGlobalVar[index + 1].reference ;
        temp.type = mGlobalVar[index + 1].type ;
        mGlobalVar[index + 1].array_size = mGlobalVar[index].array_size ;
        mGlobalVar[index + 1].name = mGlobalVar[index].name ;
        mGlobalVar[index + 1].reference = mGlobalVar[index].reference ;
        mGlobalVar[index + 1].type = mGlobalVar[index].type ;
        mGlobalVar[index].array_size = temp.array_size ;
        mGlobalVar[index].name = temp.name ;
        mGlobalVar[index].reference = temp.reference ;
        mGlobalVar[index].type = temp.type ;
      } // if()   

  // cout << mFuncCallArg.size() << endl ; 
  for ( int j = 0 ; j < mFuncCallArg.size() ; j++ )
    for ( int i = 0 ; i < mGlobalVar.size() ; i++ ) {
      if ( mGlobalVar[i].name == mFuncCallArg[j] ) {
        if ( mGlobalVar[i].type == 2 )
          cout << "int" ;
        else if ( mGlobalVar[i].type == 3 )
          cout << "float" ;
        else if ( mGlobalVar[i].type == 4 )
          cout << "char" ;
        else if ( mGlobalVar[i].type == 5 )
          cout << "string" ;
        else if ( mGlobalVar[i].type == 6 )
          cout << "bool" ;  
        cout << " " << mGlobalVar[i].name ;
        if ( mGlobalVar[i].array_size != 0 )
          cout << "[ " << mGlobalVar[i].array_size << " ]" ;
        cout << " ;\n" ;
      } // if()
    } // for()
} // Parser::ListVar()

void Parser::PrintSpace( bool temp, int num ) {
  if ( temp )
    for ( int i = 0 ; i < num ; i ++ )
      cout << " " ;
} // Parser::PrintSpace()

bool Parser::Compare( string str ) {
  for ( int i = 0 ; i < mGlobalFunct.size() ; i++ )
    if ( mGlobalFunct[i].name == str ) 
      return true ;
  return false ;
} // Parser::Compare()

void Parser::ListFunct() {
  FunctTAB temp ;
  for ( int pass = 1; pass < mGlobalFunct.size() ; ++pass ) 
    for ( int index = 0; index < mGlobalFunct.size() - pass ; index++ ) 
      if ( mGlobalFunct[index + 1].name > mGlobalFunct[index].name ) { 
        temp.argument.assign( mGlobalFunct[index + 1].argument.begin(),
        mGlobalFunct[index + 1].argument.end() ) ; 
        temp.name = mGlobalFunct[index + 1].name ;
        temp.cpStat.assign( mGlobalFunct[index + 1].cpStat.begin(), 
        mGlobalFunct[index + 1].cpStat.end() ) ; 
        temp.type = mGlobalFunct[index + 1].type ;
        mGlobalFunct[index + 1].argument.assign( mGlobalFunct[index].argument.begin(),
        mGlobalFunct[index].argument.end() ) ;
        mGlobalFunct[index + 1].name = mGlobalFunct[index].name ;
        mGlobalFunct[index + 1].cpStat.assign( mGlobalFunct[index].cpStat.begin(), 
        mGlobalFunct[index].cpStat.end() ) ;
        mGlobalFunct[index + 1].type = mGlobalFunct[index].type ;
        mGlobalFunct[index].cpStat.assign( temp.cpStat.begin(), temp.cpStat.end() ) ;
        mGlobalFunct[index].name = temp.name ;
        mGlobalFunct[index].argument.assign( temp.argument.begin(), temp.argument.end() ) ;
        mGlobalFunct[index].type = temp.type ; 
        // swap( mGlobalFunct[index + 1], mGlobalFunct[index] ) ;
      } // if() 

  // for ( int j = 0 ; j < mFuncCallArg.size() ; j++ )
  int space = 0 ;
  for ( int i = 0 ; i < mGlobalFunct.size() ; i++ ) {
    if ( mFuncCallArg[0] == mGlobalFunct[i].name )  {
      if ( mGlobalFunct[i].type == 2 )
        cout << "int" ;
      else if ( mGlobalFunct[i].type == 3 )
        cout << "float" ;
      else if ( mGlobalFunct[i].type == 4 )
        cout << "char" ;
      else if ( mGlobalFunct[i].type == 5 )
        cout << "string" ;
      else if ( mGlobalFunct[i].type == 6 )
        cout << "bool" ; 
      cout << " " << mGlobalFunct[i].name << "( " ;
      for ( int k = 0 ; k < mGlobalFunct[i].argument.size() ; k++ ) {
        if ( mGlobalFunct[i].argument[k].type == 2 )
          cout << "int" ;
        else if ( mGlobalFunct[i].argument[k].type == 3 )
          cout << "float" ;
        else if ( mGlobalFunct[i].argument[k].type == 4 )
          cout << "char" ;
        else if ( mGlobalFunct[i].argument[k].type == 5 )
          cout << "string" ;
        else if ( mGlobalFunct[i].argument[k].type == 6 )
          cout << "bool" ;  
        cout << " " ; 
        // if ( mGlobalFunct[i].argument[k].reference )
          // cout << "& " ;
        cout << mGlobalFunct[i].argument[k].name ;
        // if ( mGlobalFunct[i].argument[k].array_size != 0 )
          // cout << "[ " << mGlobalFunct[i].argument[k].array_size << " ] " ;
        // if ( k < mGlobalFunct[i].argument.size()-1 )
          // cout << ", " ;
      } // for()

      bool init = true ;
      cout << " )" ;
      for ( int u = 0 ; u < mGlobalFunct[i].cpStat.size() ; u++ ) { 
        if ( mGlobalFunct[i].cpStat[u] == "}" ) {
          cout << "}\n" ; 
          space = space - 2 ; 
          init = true ; 
        } // if()

        PrintSpace( init, space );
        if ( mGlobalFunct[i].cpStat[u] == "{" ) {
          cout << " {\n" ; 
          space = space + 2 ;
          init = true ; 
        } // if() 
        else if ( mGlobalFunct[i].cpStat[u] == ";" ) {
          cout << ";\n" ;
          init = true ;  
        } // if()
        else if ( Compare( mGlobalFunct[i].cpStat[u] ) ) {
          cout << mGlobalFunct[i].cpStat[u] << mGlobalFunct[i].cpStat[u+1] ;
          cout << " " << mGlobalFunct[i].cpStat[u+2] << " " <<  mGlobalFunct[i].cpStat[u+3] ;
          
          u = u + 4 ;
        } // if()
        else if ( mGlobalFunct[i].cpStat[u] != "}" ) {
          cout << mGlobalFunct[i].cpStat[u] << " " ;
          init = false  ;  
        } // else
      } // for()
    } // if()
  } // for()

  /*
  cout << mGlobalFunct[0].name << mGlobalFunct[0].type ;
  for ( int l = 0 ; l < mGlobalFunct[0].cpStat.size() ; l++ )
    cout << mGlobalFunct[0].cpStat[l] ;  
  */
} // Parser::ListFunct()

int main() {
  string num ;
  cin >> num ;
  char ch ;
  cin.get( ch ) ; // Get 換行 
  // Scaner scaner1 ;
  // scaner1.Init() ;
  Parser parser ;
  parser.Init() ;
} // main()


