# readmeParser is a C CLI tool, built on lines with the actual readme documentation.

## It generates a html out of the given readme file.

Since I have used MAX_LEN = 1000 so I have capped that the program should work reasonably well when the number of characters in a single line, and the number of lines in the document, are below my MAX_LEN. Can be dynamically grown or shrinked later on.

Also feel free to edit the templates.html file, to get your own stylings. And there should only be on {% start %} with exact spacing present in the file for the start token to function;


Usage:           
```
$ readmeParser -i input.md -o output.html
```

## Allowed input formats are .md, .txt, .csv.
## Generates by default output.html
## But can be tweaked with the -o flag

## Flags
<list>
1. -i -> for input files
2. -o -> for output files
3. -h -> for help or documentation
</list>
