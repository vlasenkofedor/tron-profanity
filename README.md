# Tron-profanity

A high-performance Tron (TRX) vanity address generator using GPU acceleration.

![](screenshot/demo.gif)

## Features

- **High Performance**: accelerated by GPU (OpenCL).
- **Customizable**: Supports prefix and suffix matching.
- **Secure**: Fixed private key vulnerability found in the original profanity tool.
- **Cross-Platform**: Supports Windows, Linux, and macOS.

## Building

### Windows

1. Open `profanity.sln` with Visual Studio.
2. Build the solution (Release mode recommended).

### Linux

Requirements: `g++`, OpenCL headers/drivers.

```bash
g++ Dispatcher.cpp Mode.cpp precomp.cpp profanity.cpp SpeedSample.cpp -ICurl -IOpenCL -o profanity
```

### macOS

Requirements: Xcode Command Line Tools.

```bash
make
```

## Usage

Run the tool from the command line:

```bash
./profanity [OPTIONS]
# OR
./profanity <Suffix> [CaseSensitive]
```

### Modes

| Mode | Description |
| :--- | :--- |
| `<Suffix>` | Find address ending with this suffix (e.g. GasPay). |
| `[CaseSensitive]` | Optional. Set to '1' or 'true' to enforce case match. |

### Options

| Option | Description |
| :--- | :--- |
| `--help` | Show help information. |
| `--matching` | Matching input file. |
| `--output` | Output file. |
| `--skip` | Skip device index. |

### Examples

**Basic Usage:**

```bash
./profanity GasPay           # Find addresses ending in 'GasPay', case-insensitive
./profanity GasPay 1         # Find addresses ending in 'GasPay', case-sensitive
./profanity X                # Fastest mode, find any address ending in 'X'
```

**Advanced Usage:**

```bash
./profanity --matching profanity.txt
./profanity --matching profanity.txt --skip 1
./profanity --matching profanity.txt --prefix-count 1 --suffix-count 8
./profanity --matching profanity.txt --prefix-count 1 --suffix-count 10 --quit-count 1
./profanity --matching profanity.txt --output result.txt
./profanity --matching profanity.txt --post http://127.0.0.1:7002/api
./profanity --matching TCPV1F6cKV62UyKStyugB1ggxMY1E3CCCC --prefix-count 2 --suffix-count 4 --quit-count 1
```

## Security Note

This version includes a fix for the random seed generation vulnerability found in the original ethereum-profanity tool. However, for high-value accounts, it is always recommended to use hardware wallets or multi-sig setups.

## License

MIT
