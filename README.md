# OurC-Interpreter 
以 C++ 實作的 **OurC 直譯器**（C 語言子集），可以逐行讀入程式碼，檢查詞彙與文法、找出錯誤並執行。

- 使用語言：C++
- 開發環境：Visual Studio
- 課程：中原大學 資訊工程學系 程式語言（PL）課程專題

---

## 目錄

- [專案介紹](#專案介紹)
- [功能](#功能)
- [系統架構](#系統架構)
- [錯誤處理](#錯誤處理)
- [編譯與執行](#編譯與執行)
- [執行範例](#執行範例)
- [OurC 文法](#ourc-文法)

---

## 專案介紹

本專題用 C++ 從零開始寫一個 OurC 直譯器。OurC 是課程定義的 C 語言子集，專題分成四個階段，難度逐步增加：

| 階段 | 內容 | 完成狀態 |
|---|---|:---:|
| Project 1 | 基本運算式計算與變數宣告 | ✅ |
| Project 2 | OurC 完整文法檢查（syntax check） | ✅ |
| Project 3 | 在文法檢查之外加上執行能力，輸出運算結果 | ✅ |
| Project 4 | 支援函式呼叫（function call） | ✅ |

## 功能

- **詞彙分析（Lexer）**：把輸入切成 token，支援識別字、整數、浮點數、字元、字串常數，以及 `++`、`+=`、`&&`、`<<` 等多字元運算子。
- **語法分析（Parser）**：依照課程提供的 EBNF 文法，用 **遞迴下降（Recursive Descent Parsing）** 實作。
- **支援的語法**
  - 型別：`int`、`char`、`float`、`string`、`bool`、`void`
  - 變數與陣列宣告
  - 函式定義（支援 call-by-reference `&` 參數）
  - 條件式與迴圈：`if / else`、`while`、`do-while`
  - 完整的運算子優先順序：算術、比較、邏輯、位元、位移、三元運算子 `?:`、複合指定（`+=`、`-=`……）、`++` / `--`
- **錯誤偵測**：可以分辨 lexical、syntactic、semantic 三種錯誤，並回報行號。
- **內建函式**：

  | 函式 | 說明 |
  |---|---|
  | `ListAllVariables();` | 列出所有已定義的變數 |
  | `ListAllFunctions();` | 列出所有已定義的函式 |
  | `ListVariable("name");` | 印出指定變數的定義 |
  | `ListFunction("name");` | 印出指定函式的定義 |
  | `Done();` | 結束程式 |

## 系統架構

```
輸入程式碼
   │
   ▼
┌──────────┐   token   ┌──────────────┐        ┌──────────────┐
│  Lexer   │ ────────▶ │    Parser    │ ─────▶ │   Executor   │
│ 詞彙分析 │           │ 遞迴下降解析 │        │ 執行／輸出結果│
└──────────┘           └──────────────┘        └──────────────┘
                              │
                              ▼
                      ┌──────────────┐
                      │ Symbol Table │
                      │ 變數／函式表 │
                      └──────────────┘
```

## 錯誤處理

| 錯誤類型 | 說明 | 範例 |
|---|---|---|
| Lexical error | 出現無法辨識的字元 | `int a @ 3;` |
| Syntactic error | token 合法，但不符合文法 | `int a = ;` |
| Semantic error | 使用未宣告的識別字 | `b = 5;`（`b` 未宣告） |

發生錯誤時會回報行號，並略過該行剩下的輸入，繼續讀下一個指令。

## 編譯與執行

```bash
# 編譯
g++ -std=c++11 -O2 -o ourc main.cpp

# 執行（互動輸入）
./ourc

# 或從檔案讀入測資
./ourc < input.txt
```

> 依課程測資格式，程式開始時會先讀入一行測資編號，再開始讀 OurC 程式碼。

## 執行範例

**輸入**

```c
int a, b[10];
a = 3 + 4 * 2;
void Swap( int &x, int &y ) {
  int t;
  t = x; x = y; y = t;
}
ListAllFunctions();
int c @ 5;
c = ;
d = 10;
Done();
```

**輸出**

```
Our-C running ...
> Definition of a entered ...
Definition of b entered ...
> Statement executed ...
> Definition of Swap() entered ...
> Swap()
Statement executed ...
> Line 1 : unrecognized token with first char : '@'
> Line 1 : unexpected token : ';'
> Line 1 : undefined identifier : 'd'
> Our-C exited ...
```
## OurC 文法

以下列出主要的文法規則，完整的 EBNF 文法請參考 [OurC_Grammar.pdf](OurC_Grammar.pdf)。

```ebnf
user_input
    : ( definition | statement ) { definition | statement }

definition
    :           VOID Identifier function_definition_without_ID
    | type_specifier Identifier function_definition_or_declarators

type_specifier
    : INT | CHAR | FLOAT | STRING | BOOL

statement
    : ';'
    | expression ';'
    | RETURN [ expression ] ';'
    | compound_statement
    | IF '(' expression ')' statement [ ELSE statement ]
    | WHILE '(' expression ')' statement
    | DO statement WHILE '(' expression ')' ';'
```

運算子優先順序（由低到高）：

| 優先順序 | 運算子 |
|:---:|---|
| 1 | `=` `+=` `-=` `*=` `/=` `%=` |
| 2 | `?:` |
| 3 | `\|\|` |
| 4 | `&&` |
| 5 | `\|` |
| 6 | `^` |
| 7 | `&` |
| 8 | `==` `!=` |
| 9 | `<` `>` `<=` `>=` |
| 10 | `<<` `>>` |
| 11 | `+` `-` |
| 12 | `*` `/` `%` |
| 13 | 單元運算子 `+` `-` `!`、`++` `--` |
