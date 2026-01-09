#ifndef HPP_HELP
#define HPP_HELP

#include <string>

const std::string g_strHelp = R"(
Usage: ./profanity [OPTIONS]
   OR: ./profanity <Suffix> [CaseSensitive]

  Modes:
    <Suffix>            Find address ending with this suffix (e.g. GasPay)
    [CaseSensitive]     Optional. Set to '1' or 'true' to enforce case match.

  Options:
    --help              Show help information
    --matching          Matching input file
    --output            Output file
    --skip              Skip device index

  Examples:
    ./profanity GasPay           (Find addresses ending in 'GasPay', case-insensitive)
    ./profanity GasPay 1         (Find addresses ending in 'GasPay', case-sensitive)
    ./profanity X                (Fastest mode, find any address ending in 'X')

  Advanced Examples:
    ./profanity --matching profanity.txt
    ./profanity --matching profanity.txt --skip 1
    ./profanity --matching profanity.txt --prefix-count 1 --suffix-count 8
    ./profanity --matching profanity.txt --prefix-count 1 --suffix-count 10 --quit-count 1
    ./profanity --matching profanity.txt --output result.txt
    ./profanity --matching profanity.txt --post http://127.0.0.1:7002/api
    ./profanity --matching TCPV1F6cKV62UyKStyugB1ggxMY1E3CCCC --prefix-count 2 --suffix-count 4 --quit-count 1
)";

#endif /* HPP_HELP */
