# Agnesizer

A very basic counter app for Mac OS 9.

## Features
- Displays Agnes Tachyon.
- Counts (button press increments the counter).

Tested on Mac OS 9.2; I haven't tested it on any other OS. Written with CodeWarrior IDE. My very first C & Toolbox project. Licensed under GPLv3.

## Compiling

Import the XML file in CodeWarrior, then select **Project > Make**.

If you hit an error, it's likely due to line endings (`\r` for classic Mac OS vs. `\n`, usually POSIX). Convert `\n` to `\r`.
Example:
```
for f in Agnesizer.c Agnesizer.xml; do
  tr '\n' '\r' < "$f" > /tmp/"$f"
  doas hcopy -r /tmp/"$f" ":Agnesizer Source:$f"
  doas hattrib -t TEXT -c CWIE ":Agnesizer Source:$f"
done
```

## Disclaimer

Not affiliated with Cygames. Agnes Tachyon is a character from Umamusume: Pretty Derby by Cygames, and also the name of a real racehorse.
