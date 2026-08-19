ios_base                          // 所有流的顶层基类（非模板）
└─ basic_ios<CharT, Traits>       // 模板化基础流类（CharT=字符类型）
   ├─ basic_istream<CharT, Traits>  // 输入流基类
   │  ├─ istream (CharT=char)        // 窄字符输入流（实例化）
   │  │  └─ cin                      // 标准输入（窄，你用的cin）
   │  └─ wistream (CharT=wchar_t)    // 宽字符输入流（实例化）
   │     └─ wcin                     // 标准输入（宽，你问的wcin）
   │
   ├─ basic_ostream<CharT, Traits>  // 输出流基类
   │  ├─ ostream (CharT=char)        // 窄字符输出流
   │  │  ├─ cout                     // 标准输出（缓冲）
   │  │  ├─ cerr                     // 标准错误（无缓冲，不重定向）
   │  │  └─ clog                     // 标准日志（缓冲，可重定向）
   │  └─ wostream (CharT=wchar_t)    // 宽字符输出流
   │     ├─ wcout                    // 宽标准输出
   │     ├─ wcerr                    // 宽标准错误
   │     └─ wclog                    // 宽标准日志
   │
   └─ basic_iostream<CharT, Traits> // 双向流基类（同时继承输入+输出）
      ├─ iostream (CharT=char)       // 窄双向流（如socket流）
      └─ wiostream (CharT=wchar_t)   // 宽双向流

// 其他派生流（同属basic_ios分支，非标准输入输出）：
// - basic_ifstream/ifstream/wifstream（文件输入流）
// - basic_ofstream/ofstream/wofstream（文件输出流）
// - basic_stringstream/stringstream/wstringstream（字符串流）


================================================================================
                        C++ STREAM HIERARCHY
================================================================================

  ios_base                                          [non-template base]
    |
    |  inherits
    v
  basic_ios<CharT, Traits>                          [template]
    |
    |  inherits
    +-----------------------+-----------------------+
    |                       |                       |
    v                       v                       v
  basic_istream<CT,T>      basic_ostream<CT,T>      basic_iostream<CT,T>
    |                       |                       |
    |  instantiates         |  instantiates         |  instantiates
    v                       v                       v
  istream                   ostream                 iostream
  wistream                  wostream                wiostream
    |                       |                       |
    |  global obj           |  global obj           |  (composed by
    v                       v                       |   file/string
  cin  wcin                 cout  wcout            |   stream below)
  (+ cerr/clog/wcerr/       (+ cerr/clog/           |
     wclog)                  wcerr/wclog)           |
                                                |
                                                v
                                      basic_streambuf<CT,T>
                                                    |
                                                    |  instantiates
                                                    v
                                                  streambuf
                                                  wstreambuf