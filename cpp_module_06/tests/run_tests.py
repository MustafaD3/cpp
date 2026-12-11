#!/usr/bin/env python3
"""Run on Linux with Python 3, GNU make and a C++ compiler. No Python packages."""
import math
import os
from pathlib import Path
import random
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
COUNT = 0


def run(args, cwd=ROOT, expected=0, env=None):
    result = subprocess.run([str(a) for a in args], cwd=cwd, text=True,
                            capture_output=True, env=env)
    if result.returncode != expected:
        raise AssertionError(f"{args}: exit {result.returncode}\n"
                             f"{result.stdout}{result.stderr}")
    return result.stdout


def check(condition, message):
    global COUNT
    assert condition, message
    COUNT += 1


def scalar(value, binary=None):
    output = run([binary or ROOT / 'ex00/convert', value])
    lines = output.splitlines()
    check(len(lines) == 4, f"four results: {value!r}")
    result = dict(line.split(': ', 1) for line in lines)
    check(list(result) == ['char', 'int', 'float', 'double'], 'result order')
    return result


def main():
    flags = ['-Wall', '-Wextra', '-Werror', '-std=c++98', '-pedantic-errors']
    exercises = [('ex00', 'convert'), ('ex01', 'serializer'), ('ex02', 'identify')]
    for directory, binary in exercises:
        folder = ROOT / directory
        run(['make', 'fclean'], cwd=folder)
        run(['make', '-j4'], cwd=folder)
        stamp = (folder / binary).stat().st_mtime_ns
        run(['make'], cwd=folder)
        check((folder / binary).stat().st_mtime_ns == stamp,
              f'{directory}: no unnecessary relink')
        header = next(folder.glob('*.hpp'))
        result = subprocess.run(['make', '-q', '-W', header.name], cwd=folder)
        check(result.returncode == 1, f'{directory}: header dependency')
        run(['make', '-j4', 're'], cwd=folder)
        run(['make', 'clean'], cwd=folder)
        check((folder / binary).exists() and not list(folder.glob('*.o'))
              and not list(folder.glob('*.d')), f'{directory}: clean')
        run(['make', 'fclean'], cwd=folder)
        check(not (folder / binary).exists(), f'{directory}: fclean')
        run(['make', '-j4'], cwd=folder)
    print('PASS: builds, dependencies, no relink, clean/fclean/re')

    check(scalar('0') == {'char': 'Non displayable', 'int': '0',
          'float': '0.0f', 'double': '0.0'}, 'subject: zero')
    check(scalar('42.0f') == {'char': "'*'", 'int': '42',
          'float': '42.0f', 'double': '42.0'}, 'subject: float')
    check(scalar('nan') == {'char': 'impossible', 'int': 'impossible',
          'float': 'nanf', 'double': 'nan'}, 'subject: nan')
    for value in ['nan', 'nanf', '+inf', '-inf', '+inff', '-inff']:
        result = scalar(value)
        canonical = value[:-1] if value in ['nanf', '+inff', '-inff'] else value
        check(result == {'char': 'impossible', 'int': 'impossible',
                         'float': canonical + 'f', 'double': canonical}, value)
    for value, number in [('a', 97), ("'a'", 97), ("'7'", 55), (' ', 32),
                          ('~', 126), ('-42', -42), ('+42', 42), ('00042', 42),
                          ('65.9', 65), ('-65.9', -65), ('1e2', 100),
                          ('1E+2f', 100), ('.5', 0), ('-.5f', 0), ('42.', 42),
                          ('2147483647', 2147483647),
                          ('-2147483648', -2147483648),
                          ('2147483647.9', 2147483647),
                          ('-2147483648.9', -2147483648)]:
        check(scalar(value)['int'] == str(number), value)
    for value in ['2147483648.0', '-2147483649.0', '2147483647.0f', '1e100']:
        check(scalar(value)['int'] == 'impossible', value)
    for value in ['', 'hello', '1.2.3', '42abc', '--42', '++42', '1e', '1e+',
                  '1e-f', '1.0ff', '42f', '0x42', ' 42', '42 ', 'NaN',
                  'nan(payload)', '1,5', '2147483648', '-2147483649',
                  '1e999', '-1e999', '1e50f', "'ab'"]:
        check(set(scalar(value).values()) == {'impossible'}, repr(value))
    for value, expected in [('31', 'Non displayable'), ('32', "' '"),
                            ('126', "'~'"), ('127', 'Non displayable'),
                            ('128', 'impossible'), ('-129', 'impossible')]:
        check(scalar(value)['char'] == expected, value)
    check(scalar('1e100')['float'] == 'impossible', 'double to float overflow')
    for value in ['-0.0', '-0.0f']:
        result = scalar(value)
        check(result['float'] == '-0.0f' and result['double'] == '-0.0',
              'negative zero')
    for value in ['1e-40f', '1e-300']:
        check(float(scalar(value)['double']) > 0, 'small representable values')
    result = scalar('16777217.0f')
    check(result['int'] == '16777216' and float(result['double']) == 16777216,
          'parse to actual float before other casts')
    for sign in ['', '-']:
        result = scalar(sign + '3.40282346638528859811704183484516925440e+38f')
        check(result['int'] == 'impossible'
              and float(result['double']) == float(sign + '3.4028234663852886e+38')
              and math.isfinite(float(result['float'][:-1])), 'FLT_MAX')
        result = scalar(sign + '1.7976931348623157e308')
        check(result['float'] == 'impossible'
              and float(result['double']) == float(sign + '1.7976931348623157e308'),
              'DBL_MAX')
        for value in ['3.402824e38f', '1.797694e308']:
            check(set(scalar(sign + value).values()) == {'impossible'},
                  'source floating overflow')
        for value, expected in [('1.1754943508222875e-38f', 1.1754943508222875e-38),
                                ('1.401298464324817e-45f', 1.401298464324817e-45),
                                ('2.2250738585072014e-308', 2.2250738585072014e-308),
                                ('4.9406564584124654e-324', 5e-324)]:
            result = scalar(sign + value)
            check(float(result['double']) == (-expected if sign else expected),
                  'smallest normal and subnormal values')
    for code in range(32, 127):
        character = chr(code)
        expected = code - ord('0') if character.isdigit() else code
        check(scalar(character)['int'] == str(expected), 'printable ASCII input')
    rng = random.Random(42)
    for _ in range(150):
        number = rng.randint(-2147483648, 2147483647)
        check(scalar(str(number))['int'] == str(number), 'integer round trip')
    for _ in range(100):
        value = f'{rng.uniform(-1e6, 1e6):.8f}'
        check(scalar(value)['int'] == str(math.trunc(float(value))), 'truncation')
    run([ROOT / 'ex00/convert'], expected=1)
    run([ROOT / 'ex00/convert', '1', '2'], expected=1)
    print('PASS: scalar examples, grammar, boundaries, specials, 250 numeric cases')

    output = run([ROOT / 'ex01/serializer'])
    for expected in ['Same pointer: true', 'Restored data: 42, Module 06, 98.5',
                     'Change through restored pointer: 84', 'Null round trip: true']:
        check(expected in output, expected)
    output = run([ROOT / 'ex02/identify'])
    for kind in 'ABC':
        check(f'Known {kind} (pointer / reference):\n{kind}\n{kind}\n' in output,
              f'identify {kind}')
    random_types = output.split('Random instances (pointer / reference):\n')[1]
    random_types = random_types.split('Unknown Base')[0].splitlines()
    check(len(random_types) == 20, 'ten random objects')
    for i in range(0, 20, 2):
        check(random_types[i] in 'ABC' and random_types[i] == random_types[i+1],
              'pointer and reference agree')
    check(output.count('Unknown type') == 3, 'null and unknown base')
    print('PASS: serialization identity/data, known/random/unknown/null identification')

    with tempfile.TemporaryDirectory(prefix='cpp06-tests-') as temporary:
        temporary = Path(temporary)
        api_sources = {
            'ex00': r'''
#include "ScalarConverter.hpp"
#include <iostream>
#include <sstream>
#include <string>
int main()
{
    std::ostringstream captured;
    std::streambuf *saved = std::cout.rdbuf(captured.rdbuf());
    const std::ios::fmtflags flags = std::cout.flags();
    const std::streamsize precision = std::cout.precision();
    ScalarConverter::convert("42.0f");
    ScalarConverter::convert("nan");
    ScalarConverter::convert("a");
    const bool unchanged = flags == std::cout.flags()
        && precision == std::cout.precision();
    std::cout.rdbuf(saved);
    const std::string expected =
        "char: '*'\nint: 42\nfloat: 42.0f\ndouble: 42.0\n"
        "char: impossible\nint: impossible\nfloat: nanf\ndouble: nan\n"
        "char: 'a'\nint: 97\nfloat: 97.0f\ndouble: 97.0\n";
    return unchanged && captured.str() == expected ? 0 : 1;
}
''',
            'ex01': r'''
#include "Serializer.hpp"
#include <cassert>
int main()
{
    Data objects[3];
    for (int i = 0; i < 3; ++i)
    {
        objects[i].id = i;
        objects[i].name = "independent test";
        objects[i].score = i + 0.5;
        Data *restored = Serializer::deserialize(Serializer::serialize(&objects[i]));
        assert(restored == &objects[i]);
        assert(restored->id == i && restored->name == objects[i].name);
        assert(restored->score == objects[i].score);
    }
    Data *heap = new Data;
    heap->name = "heap object";
    Data *restored = Serializer::deserialize(Serializer::serialize(heap));
    assert(restored == heap && restored->name == "heap object");
    Data copy(*restored);
    Data assigned;
    assigned = copy;
    assigned = assigned;
    assert(assigned.name == "heap object");
    delete restored;
    return 0;
}
''',
            'ex02': r'''
#include "Identify.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <cassert>
#include <iostream>
#include <sstream>
class DestructorProbe : public Base
{
public:
    static bool destroyed;
    virtual ~DestructorProbe();
};
bool DestructorProbe::destroyed = false;
DestructorProbe::~DestructorProbe() { destroyed = true; }
int main()
{
    Base *probe = new DestructorProbe;
    delete probe;
    assert(DestructorProbe::destroyed);
    std::ostringstream captured;
    std::streambuf *saved = std::cout.rdbuf(captured.rdbuf());
    for (int i = 0; i < 1000; ++i)
    {
        Base *object = generate();
        assert(object != 0);
        assert(dynamic_cast<A *>(object) || dynamic_cast<B *>(object)
               || dynamic_cast<C *>(object));
        captured.str("");
        identify(object);
        const std::string pointerResult = captured.str();
        captured.str("");
        identify(*object);
        assert(pointerResult == captured.str());
        assert(pointerResult == "A\n" || pointerResult == "B\n"
               || pointerResult == "C\n");
        delete object;
    }
    std::cout.rdbuf(saved);
    return 0;
}
'''
        }
        for directory, binary in exercises:
            folder = ROOT / directory
            for header in folder.glob('*.hpp'):
                unit = temporary / 'header.cpp'
                unit.write_text(f'#include "{header.name}"\n'
                                f'#include "{header.name}"\nint main() {{}}\n')
                run(['c++', *flags, '-I', folder, '-fsyntax-only', unit])
                check(True, f'independent guarded header: {header.name}')
            for name in ['ScalarConverter', 'Serializer']:
                if not (folder / (name + '.hpp')).exists():
                    continue
                unit = temporary / 'private.cpp'
                unit.write_text(f'#include "{name}.hpp"\n'
                                f'int main() {{ {name} instance; }}\n')
                attempt = subprocess.run(['c++', *flags, '-I', str(folder),
                                          '-fsyntax-only', str(unit)],
                                         capture_output=True, text=True)
                check(attempt.returncode != 0 and 'private' in attempt.stderr,
                      f'{name} cannot be instantiated')
            sanitized = temporary / binary
            run(['c++', *flags, '-g', '-fsanitize=address,undefined,float-cast-overflow',
                 '-fno-omit-frame-pointer', '-fno-pie', '-no-pie',
                 *sorted(folder.glob('*.cpp')), '-o', sanitized])
            environment = dict(os.environ, ASAN_OPTIONS='detect_leaks=1:halt_on_error=1',
                               UBSAN_OPTIONS='halt_on_error=1')
            arguments = [None] if directory != 'ex00' else [
                'nan', 'nanf', '+inf', '-inff', '2147483647.0f',
                '2147483647.9', '-2147483648.9', '1e100', '1e-300',
                '1e-40f', '128.0', '-129.0', '-0.0', '', '1e999', '42']
            for argument in arguments:
                command = [sanitized] + ([] if argument is None else [argument])
                run(command, env=environment)
                check(True, 'sanitizers')
            unit = temporary / (directory + '_api.cpp')
            unit.write_text(api_sources[directory])
            api_binary = temporary / (directory + '_api')
            run(['c++', *flags, '-g', '-fsanitize=address,undefined,float-cast-overflow',
                 '-fno-omit-frame-pointer', '-fno-pie', '-no-pie', '-I', folder,
                 unit, *sorted(p for p in folder.glob('*.cpp') if p.name != 'main.cpp'),
                 '-o', api_binary])
            run([api_binary], env=environment)
            check(True, f'{directory}: independently linked public API')
    print('PASS: standalone headers, private constructors, strict C++98, ASan/UBSan/leaks')
    print('PASS: floating limits, printable ASCII, independent APIs, 1000 generated objects')

    sources = '\n'.join(p.read_text() for p in ROOT.glob('ex*/*')
                        if p.suffix in ['.cpp', '.hpp'])
    for forbidden in [r'\busing\s+namespace\b', r'\bfriend\b', r'#\s*include\s*<typeinfo>',
                      r'\b(?:malloc|calloc|realloc|free|printf|sprintf|fprintf)\s*\(',
                      r'#\s*include\s*<(?:vector|list|map|algorithm)>']:
        check(re.search(forbidden, sources) is None, forbidden)
    serializer = (ROOT / 'ex01/Serializer.cpp').read_text()
    check(serializer.count('reinterpret_cast') == 2, 'two reinterpret casts')
    identify = (ROOT / 'ex02/Identify.cpp').read_text().split('void identify(Base &p)')[1]
    check('*' not in identify and 'catch' in identify, 'reference-only identification')
    print(f'ALL PASS: {COUNT} assertions')


if __name__ == '__main__':
    main()
