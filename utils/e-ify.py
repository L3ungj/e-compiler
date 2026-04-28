with open("fi.txt", "r") as f:
    code = f.read()

for s in code.split():
    if s == "var":
        print("ee", end=" ")
    elif s == "int":
        print("e", end=" ")
    elif s == "whileNZ":
        print("e"*9, end=" ")
    elif s == "seq":
        print("e"*4, end=" ")
    elif s == "=":
        print("e"*3, end=" ")
    elif s == "+":
        print("e"*5, end=" ")
    elif s == "-":
        print("e"*6, end=" ")
    elif s == "(":
        print("e"*7, end=" ")
    elif s == ")":
        print("e"*8, end=" ")
    elif s == "print":
        print("e"*11, end=" ")
    elif s == "arr":
        print("e"*12, end=" ")
    elif s == "halt":
        print("e"*256, end=" ")
    elif s == "":
        pass
    else:
        n = int(s)
        print("e"*n, end=" ")