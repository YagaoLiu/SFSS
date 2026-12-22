## Shortest Fully-Sanitized String ##

# Description #

Here is a C++ implementation for *Shortest Fully-Sanitized String* with integer alphabet.

## Compile ##

Run `make` to compile.

## How to use ##

`./sfss_int.o a Data n Sen m k Output`

  `a` should be an integer for the size of alphabet.

  `Data` should be the file name of the set of strings. In the file, each line is a string and each character is an integer and separated with space.

  `n` should be an integer representing the number of strings in the Dataset.

  `Sen` should be the file name of the sensitive patterns. Each line is a pattern and each character is an integer and separated with space.

  `m` should be an integer representing the number of sensitive patterns.

  `k` is the forbidden length.

  `Output` is the file name for the output
  
An example:
`./sfss_int.o 4 Text.txt 1 pattern.txt 2 3 res.txt`


## LIS ##
In the folder LIS it is an R implementation for the distance matrix based on LIS distance.

## Fixes in this version (December 2026) ##

This version corrects two bugs of the previous one:

1. **Replacement of `#`** (`ssfs.h`, `main.cpp`). The search for the string that replaces a `#` could stop at states that lead to a sensitive pattern, and it always inserted at least one letter. As a result, the output could contain sensitive patterns or be longer than necessary. The valid end states are now computed exactly, and the two sides of a `#` are joined directly or with an overlap whenever this is possible.

2. **TFS** (`function.cpp`). An off-by-one error in the test that decides whether two parts of the string can be merged without a `#` is corrected. It could change a length-`k` substring that is not sensitive or leave an unnecessary `#`.

## Citation ##

Giulia Bernardini, Chang Liu, Grigorios Loukides, Alberto Marchetti-Spaccamela, Solon P. Pissis, Leen Stougie, and Michelle Sweering. Missing value replacement in strings and applications. *Data Mining and Knowledge Discovery*, 39(2):12, 2025. https://doi.org/10.1007/s10618-024-01074-3
