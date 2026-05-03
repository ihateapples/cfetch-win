
---

# cfetch-win

a lightweight system information tool written in c for windows.

this is a windows fork of **cfetch**, adapted to use windows apis and wmi for system information.

successor: [https://github.com/ihateapples/cfetch](https://github.com/ihateapples/cfetch)

---

## build

```bash id="g3gk5c"
gcc main.c system.c -o cfetch.exe -lole32 -loleaut32 -lwbemuuid
```

---

## usage

```bash id="k8p9xq"
cfetch
```

---

## preview  
![cfetch-win](https://files.catbox.moe/u9wkpg.png)

---

## license

MIT
