*This project has been created as part of the 42 curriculum by arendo.*

# ft_printf

## Description（概要）

ft_printfは、C言語の標準ライブラリ関数 `printf()` の一部を再実装したプロジェクトです。

可変長引数を扱い、指定されたフォーマット文字列に従って、標準出力に文字や数値などを出力します。

このプロジェクトの目的は、可変長引数の仕組み、書式文字列の解析、数値の変換、標準出力への書き込みについて理解することです。

### Supported Conversions（対応する変換指定子）

| 指定子 | 説明 |
|---|---|
| `%c` | 文字を出力 |
| `%s` | 文字列を出力 |
| `%p` | ポインタのアドレスを16進数で出力 |
| `%d` | 符号付き10進整数を出力 |
| `%i` | 符号付き10進整数を出力 |
| `%u` | 符号なし10進整数を出力 |
| `%x` | 小文字の16進数で出力 |
| `%X` | 大文字の16進数で出力 |
| `%%` | `%` を出力 |

## Instructions（使用方法）

### Compilation（コンパイル）

プロジェクトのルートディレクトリで以下のコマンドを実行します。

```bash
make
```

コンパイルすると、静的ライブラリ `libftprintf.a` が生成されます。

### Usage（使用例）

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Hello, %s!\n", "World");
    ft_printf("Number: %d\n", 42);
    ft_printf("Hex: %x\n", 255);
    return (0);
}
```

実行ファイルの生成例：

```bash
cc main.c libftprintf.a -o test
./test
```

### Makefile Rules

| コマンド | 説明 |
|---|---|
| `make` | ライブラリを生成 |
| `make clean` | オブジェクトファイルを削除 |
| `make fclean` | オブジェクトファイルとライブラリを削除 |
| `make re` | ライブラリを再生成 |

## Implementation（実装について）

### Program Structure（プログラム構造）

プログラムを、フォーマット文字列の解析、変換指定子の処理、各データ型の出力に分割しています。

- **ft_printf**：可変長引数の初期化と終了処理
- **print_format**：フォーマット文字列の走査と出力文字数の管理
- **handle_specifier**：変換指定子に応じた処理の振り分け
- **Output Functions**：文字、文字列、整数、ポインタなどの出力

### Algorithms and Data Structures（アルゴリズムとデータ構造）

**1. 可変長引数の管理**

`va_list`、`va_start`、`va_arg`、`va_end` を使用して、引数を順番に取得します。

**2. フォーマット文字列の解析**

文字列を先頭から走査し、`%` を検出した場合には次の文字を変換指定子として解釈します。

**3. 数値の変換**

10進数・16進数への変換には、除算と剰余演算を使用します。数値を上位桁から順に出力するため、再帰処理を利用しています。

**4. エラー処理**

`write()` の失敗を検出し、エラーを呼び出し元へ伝播します。また、戻り値の文字数が `INT_MAX` を超えないようにチェックしています。

**5. データ構造の選択**

動的なデータ構造は使用せず、フォーマット文字列の走査位置、累計出力文字数、`va_list` を中心に処理しています。

## Resources（参考資料）

### Documentation

- [printf(3) — Linux manual page](https://man7.org/linux/man-pages/man3/printf.3.html)
- [stdarg(3) — Linux manual page](https://man7.org/linux/man-pages/man3/stdarg.3.html)
- [write(2) — Linux manual page](https://man7.org/linux/man-pages/man2/write.2.html)
- 42 ft_printf Subject（Version 12.1）

### AI Usage（AIの使用について）

AIは主に以下の用途で使用しました。

- C言語の可変長引数や型の仕組みに関する質問
- 実装したコードのレビューとバグの検討
- テストケースの作成と実行結果の分析
- READMEの構成と文章の整理

実装方針の検討とコードの作成は、自分自身で行いました。

## Notes（補足）

このプロジェクトは42のft_printf課題の必須部分に対応しています。標準の`printf()`に存在するすべての書式指定機能を実装しているわけではありません。
