from itertools import groupby

def run_e_source(source_code):
    prog = list(map(len, source_code.split(' ')))
    print(prog)
    pos = 0
    while True:
        idx = prog.index(1, pos) if 1 in prog[pos:] else float('inf')
        idx2 = prog.index(2, pos) if 2 in prog[pos:] else float('inf')
        idx11 = prog.index(12, pos) if 12 in prog[pos:] else float('inf')
        idx_min = min(idx, idx2, idx11)
        if idx_min == float('inf'):
            break
        prog[idx_min+1] = -prog[idx_min+1]
        pos = idx_min + 2

    # merge 00 -> 0
    new_prog = []
    skip = False
    for i in range(len(prog)):
        if skip:
            skip = False
            continue
        if i < len(prog) - 1 and prog[i] == 0 and prog[i+1] == 0:
            new_prog.append(0)
            skip = True
        else:
            new_prog.append(prog[i])
    prog = new_prog

    # split by number 4
    stmts = [list(g) for k, g in groupby(prog, lambda x: x == 4) if not k]
    ret = []
    for stmt in stmts:
        print(stmt)
        ret.append("".join(map(conv, stmt)))
    with open("fo.txt", "w") as f:
        f.write("\n".join(ret))

def conv(e):
    if e == 1:
        return ""
    if e == 2:
        return "var"
    elif e == 3:
        return "="
    elif e == 4:
        return ";"
    elif e == 5:
        return "+"
    elif e == 6:
        return "-"
    elif e == 7:
        return "("
    elif e == 8:
        return ")"
    elif e == 9:
        return "whileNZ"
    elif e == 10:
        return "NEWL"
    elif e == 11:
        return "print "
    elif e == 12:
        return "arr"
    elif e == 256:
        return "HALT"
    elif e <= 0:
        return str(-e)
    else:
        return chr(e)


if __name__ == "__main__":
    with open("fi.txt", "r") as f:
        source_code = f.read()
    run_e_source(source_code)
