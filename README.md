# MicroShell - A Simple Unix Shell Implementation

A lightweight Unix shell implementation written in C that supports basic shell functionality including built-in commands, I/O redirection, environment variables, and external command execution.

## Features

- **Built-in Commands**:
  - `pwd` - Print current working directory
  - `cd` - Change directory (supports both absolute and relative paths, defaults to HOME)
  - `exit` - Exit the shell with "Good Bye" message
  - `export` - Set environment variables

- **Environment Variables**:
  - Variable assignment (`VAR=value`)
  - Variable expansion (`$VAR`)
  - Export command support

- **I/O Redirection**:
  - Input redirection (`<`)
  - Output redirection (`>`)
  - Error redirection (`2>`)

- **External Command Execution**:
  - Execute system programs and utilities
  - Command-line argument parsing
  - Process management with proper exit status handling

## Prerequisites

Before compiling and running the microshell, ensure you have the following installed:

```bash
sudo apt install git g++ libgtest-dev
```

## Compilation

To compile the microshell, navigate to the project directory and use the provided Makefile:

```bash
cd 08-microshell
make
```

Alternatively, you can compile manually using gcc:

```bash
gcc -o microshell microshell.c
```

## Usage

Run the compiled microshell:

```bash
./microshell
```

## Example Output

```bash
$ ./microshell
Enter a string: pwd
/home/user/project/08-microshell
Enter a string: cd ..
Enter a string: pwd
/home/user/project
Enter a string: export NAME=MicroShell
Enter a string: echo "Hello from $NAME"
Hello from MicroShell
Enter a string: ls > output.txt
Enter a string: cat < input.txt
[contents of input.txt displayed]
Enter a string: ls nonexistent 2> error.log
Enter a string: cat error.log
ls: cannot access 'nonexistent': No such file or directory
Enter a string: exit
Good Bye
$
```

## Supported Commands

### Built-in Commands

| Command | Description | Example |
|---------|-------------|---------|
| `pwd` | Print current working directory | `pwd` |
| `cd [path]` | Change directory | `cd /home/user` or `cd` (goes to HOME) |
| `exit` | Exit the shell | `exit` |
| `export VAR=value` | Set environment variable | `export PATH=/usr/bin` |

### Environment Variables

```bash
# Set variable
VAR=value

# Use variable
echo $VAR

# Export variable
export PATH=/usr/local/bin:$PATH
```

### I/O Redirection

```bash
# Input redirection
sort < input.txt

# Output redirection
ls > files.txt

# Error redirection
command 2> errors.log
```

## Project Structure

This microshell is part of the SPL01 System Programming in Linux course exercises:

```
08-microshell/
├── microshell.c    # Main shell implementation
├── Makefile        # Build configuration
└── tests.cpp       # Unit tests
```

## Testing

Run the included tests to verify functionality:

```bash
make
./tests
```

## Technical Details

- **Language**: C
- **System Calls Used**: `fork()`, `execvp()`, `wait()`, `chdir()`, `getcwd()`, `open()`, `dup2()`
- **Memory Management**: Dynamic allocation with proper cleanup
- **Process Management**: Parent-child process model with exit status tracking
- **Buffer Sizes**: Configured for large inputs (20KB input buffer, 10K arguments)

## Error Handling

The microshell includes comprehensive error handling for:
- File not found errors
- Permission denied errors
- Invalid command syntax
- Redirection errors
- Memory allocation failures

## Contributing

This is part of the [SPL01 System Programming in Linux course](https://www.udemy.com/course/spl01-system-programming-in-linux/) exercises. Contributions are welcome:

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Add tests if applicable
5. Submit a pull request

## License

This project is licensed under the GNU General Public License v3.0 - see the [LICENSE](LICENSE) file for details.

## Course Information

This microshell implementation is exercise 08 from the SPL01 System Programming in Linux course. The course covers system programming concepts including process management, file I/O, and shell implementation.
