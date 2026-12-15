void Scaner::GetChar( string str ) { 
  // keep track of line number and column number
  if ( mPreCh == '\0' ) {
    cin.get( mCurCh ) ;  // mCurCh = File.get() ;
    if ( cin.eof() )   //  set EOF signal but how to set ??
      return ;
    else {
      mNumOfColumn ++ ;
      if ( mCurCh == '\n' && str != "no" ) {
        // cout << "Her\n" ;
        mNumOfColumn = 0 ; 
        mNumOfLine++ ;  
      } // if()
    } // else
  } // if()
  else {
    mCurCh = mPreCh ;
    mPreCh = '\0' ;
  } // else 

  cout << "ch: " << mCurCh << " " << mNumOfLine << endl ;
} // Scaner::GetChar()

string Scaner::GetCurToken() {
  return mCurToken ;  
} // Scaner::GetCurToken()

void Scaner::ErrorSkip() { // skip other token after Error token until line-enter
  char ch = '\0' ;
  while (  mCurCh != '\n' && !cin.eof() ) {  // if car hide code maybe to check here !
    // cin.get( ch ) ;
    GetChar( "no" ) ;
  } // while()

  if ( cin.peek() == '\n' ) 
    cout << "Sup\n" ;
  cout << mNumOfLine << endl ;
  mCurCh = '\0' ; 
  mPreCh = '\0' ;
  mCurToken = "" ;
  mCurPeekToken = "" ;
  mPeekValue = 0.0 ;
} // Scaner::ErrorSkip()

void Scaner::GetNoWhiteSpaceChar() {
  // get the next non-white-space char and " skip comment " !! 
  cout << "BYA " << mNumOfLine << endl ;
  GetChar( "yyds" ) ;
  if ( mCurCh == '\n' ) 
    cout << "YA " << mNumOfLine << endl ;
  while ( ( IsWhiteSpace( mCurCh ) && !cin.eof() ) || ( mCurCh == '/' && cin.peek() == '/' )  ) { 
    if ( mCurCh == '/' && cin.peek() == '/' ) {
      if ( !mHaveToken )
        mNumOfLine-- ;
      while ( mCurCh != '\n' && !cin.eof() )
        GetChar( "yyds" ) ;
      if ( mFirstComment ) {
        mNumOfLine-- ;
        mFirstComment = false ;
      } // if()
    } // if()

    GetChar( "yyds" ) ;  
  } // while()  

} // Scaner::GetNoWhiteSpaceChar()

void Scaner::GetNum( Type& tokenType, float& tokenValue ) {
  if ( mCurCh == '.' ) {  // start with dot
    mCurToken = mCurToken + mCurCh ;  
    mFloat_OP = true ;
    GetChar( "yyds" ) ;
    while ( IsDigit( mCurCh ) && !cin.eof() ) {
      mCurToken = mCurToken + mCurCh ;
      GetChar( "yyds" ) ;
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
      GetChar( "yyds" ) ;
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
    GetChar( "yyds" ) ;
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
      GetChar( "yyds" ) ; 
    } // if()
    else if ( cin.peek() == '<' ) { 
      tokenType = LS ;
      mCurToken = "<<" ;
      GetChar( "yyds" ) ; 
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
      GetChar( "yyds" ) ; 
    } // if()
    else if ( cin.peek() == '>' ) {
      tokenType = RS ;
      mCurToken = ">>" ;
      GetChar( "yyds" ) ; 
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
      GetChar( "yyds" ) ; 
    } // if()
    else if ( cin.peek() == '=' ) {
      tokenType = PE ;
      mCurToken = "+=" ;
      GetChar( "yyds" ) ; 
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
      GetChar( "yyds" ) ;   
    } // if()
    else if ( cin.peek() == '=' ) {
      tokenType = ME ;
      mCurToken = "-=" ;
      GetChar( "yyds" ) ;   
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
      GetChar( "yyds" ) ;   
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
      GetChar( "yyds" ) ;   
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
      GetChar( "yyds" ) ; 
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
      GetChar( "yyds" ) ; 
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
      GetChar( "yyds" ) ; 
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
      GetChar( "yyds" ) ; 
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
      GetChar( "yyds" ) ; 
    } // if()
    else {
      tokenType = BIT_OR ;
      mCurToken = "|" ;  
    } // else
  } // if() 
  else if ( mCurCh == ';' ) { // ; ( SEMICOLON )
    // cout << "a" << mPreCh << "a\n" ;
    tokenType = SEMICOLON ;
    mCurToken = ";" ;    
    if ( cin.peek() == '\n' )
      cin.get( mCurCh ) ;
    // cout << "last: " << mNumOfLine << endl ;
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
    GetChar( "yyds" ) ;
    mCurToken = mCurCh ;
    GetChar( "yyds" ) ; 
    if ( mCurCh != '\'' )
      ; // maybe error ? 
    tokenType = CONSTANT ;
    tokenValue = 888 ; 
    // tokenValue = FindIDValue( mCurToken ) ;
  } // if()
  else if ( mCurCh == '\"' ) {
    // mCurToken = "" ;
    GetChar( "yyds" ) ;
    tokenType = CONSTANT ;
    tokenValue = 999 ;
    while ( mCurCh != '\"' ) {
      // tokenType = STRING ;
      if ( mCurCh == '\\' ) {
        if ( cin.peek() == 't' ) {
          mCurToken = mCurToken + '\t' ;
          GetChar( "yyds" ) ;  
        } // if() 
        else if ( cin.peek() == 'n' ) {
          mCurToken = mCurToken + '\n' ;
          GetChar( "yyds" ) ; 
        } // if()
        else if ( cin.peek() == '\\' ) {
          mCurToken = mCurToken + '\\' ;
          GetChar( "yyds" ) ; 
        } // if() 
        else if ( cin.peek() == '\'' ) {
          mCurToken = mCurToken + '\'' ;
          GetChar( "yyds" ) ; 
        } // if()
        else if ( cin.peek() == '\"' ) {
          mCurToken = mCurToken + '\"' ;
          GetChar( "yyds" ) ; 
        } // if()
        else 
          mCurToken = mCurToken + mCurCh ;
      } // if()
      else
        mCurToken = mCurToken + mCurCh ;
      GetChar( "yyds" ) ;    
    } // while()   

    // tokenValue = FindIDValue( mCurToken ) ;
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
  
  cout << mNumOfLine << endl ;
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
