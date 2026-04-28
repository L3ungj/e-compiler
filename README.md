# e Compiler
e is an esoteric programming language that only uses the characters 'e' and ' ' created by Tom Salter. The aim of this repository is to write a compiler for this language written in C using the compiler creation tools, flex and bison. 

# EC and EE
Upon running `make`, two executables will be created, `ec` and `ee`.  

`ec` is the e-compiler, which compiles e code (`*.e`) into e-executables (`*.ee`). 

```./ec example.e -o example.ee```

`ee` is the e-executor, which executes e-executables (`*.ee`).

```./ee example.ee```

# Error Messages
The compiler prints the default error messages from flex and bison, so they are very poor. 

(since the language will "delete" all your system files upon syntax or parse error, what's the point of error messages anyway?)