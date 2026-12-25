with open("words_alpha.txt", "r") as f:
    words = [line.strip() for line in f if line.strip()]

with open("dictionary.h", "w") as out:
    out.write("#ifndef DICTIONARY_H\n")
    out.write("#define DICTIONARY_H\n\n")
    out.write(f"#define DICTIONARY_SIZE {len(words)}\n\n")
    out.write("static const char *DICTIONARY[DICTIONARY_SIZE] = {\n")
    for w in words:
        if len(w)==5:
            out.write(f'    "{w}",\n')
    out.write("};\n\n")
    out.write("#endif\n")

