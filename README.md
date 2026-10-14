*This project has been created as part of the 42 curriculum by arendo.*

# Libft

## Description（概要）

LibftはC言語の静的ライブラリです。

標準Cライブラリを一部再実装して、文字列操作、メモリ操作、文字判定、連結リスト操作、型変換
などの関数を作成しました。

この課題では基本的なc言語の文法や基礎を深く理解するともに、ポインタ、型、動的メモリの確保、
連結リストの操作などの知識をつけ、今後の課題でも再利用できるライブラリを構築することです。

## Library Overview（ライブラリの詳細）

本ライブラリは、合計43個の関数で構成されています。

### Part 1：Libc Functions（23関数）

標準Cライブラリの関数を再実装したものです。

**文字判定・変換**
- `ft_isalpha`、`ft_isdigit`、`ft_isalnum`
- `ft_isascii`、`ft_isprint`
- `ft_toupper`、`ft_tolower`

**文字列操作**
- `ft_strlen`、`ft_strlcpy`、`ft_strlcat`
- `ft_strchr`、`ft_strrchr`
- `ft_strncmp`、`ft_strnstr`

**メモリ操作**
- `ft_memset`、`ft_bzero`
- `ft_memcpy`、`ft_memmove`
- `ft_memchr`、`ft_memcmp`

**変換・メモリ確保**
- `ft_atoi`、`ft_calloc`、`ft_strdup`

### Part 2：Additional Functions（11関数）

文字列の加工や出力などを行う独自のユーティリティ関数です。

- `ft_substr`：文字列の一部を取得する
- `ft_strjoin`：2つの文字列を連結する
- `ft_strtrim`：文字列の両端から指定文字を取り除く
- `ft_split`：指定文字で文字列を分割する
- `ft_itoa`：整数を文字列に変換する
- `ft_strmapi`：文字列の各文字に関数を適用して新しい文字列を作る
- `ft_striteri`：文字列の各文字に関数を適用する
- `ft_putchar_fd`：指定したファイルディスクリプタに1文字出力する
- `ft_putstr_fd`：文字列を出力する
- `ft_putendl_fd`：文字列と改行を出力する
- `ft_putnbr_fd`：整数を出力する

### Part 3：Linked List Functions（9関数）

単方向連結リストを操作する関数です。

- `ft_lstnew`：新しいノードを作成する
- `ft_lstadd_front`：先頭にノードを追加する
- `ft_lstadd_back`：末尾にノードを追加する
- `ft_lstsize`：ノード数を数える
- `ft_lstlast`：最後のノードを取得する
- `ft_lstdelone`：指定したノードを削除する
- `ft_lstclear`：リスト全体を削除する
- `ft_lstiter`：各ノードに関数を適用する
- `ft_lstmap`：各ノードに関数を適用し、新しいリストを作成する

## Instructions（コンパイル・使用方法）

### コンパイル

以下のコマンドでライブラリをビルドします。

```bash
make
```

生成される静的ライブラリ：

`libft.a`

その他のコマンド：

```bash
make clean    # オブジェクトファイルを削除
make fclean   # オブジェクトファイルとライブラリを削除
make re       # 再ビルド
```

### 使用方法

C言語のソースファイルでヘッダーファイルをインクルードします。

```c
#include "libft.h"
```

ライブラリをリンクしてコンパイルします。

```bash
cc main.c libft.a -o program
```

## Resources（参考資料・AI利用）

### 参考資料

- C言語のマニュアルページ（`man`）
- [cppreference — C言語リファレンス](https://en.cppreference.com/w/c)
- [Linux man-pages](https://man7.org/linux/man-pages/)

### AIの使用について

本プロジェクトでは、学習の補助およびデバッグのためにChatGPTを使用しました。

主な用途は以下のとおりです。

- ポインタ、動的メモリ管理、関数ポインタ,連結リストなどの概念の理解
- 実装した関数の動作確認とコードレビュー
- 境界条件を含むテストケースの作成
- 関数の仕様やエラー処理に関する疑問の解消
- 課題文やmanページの一部翻訳
- READMEの添削

ライブラリの各関数は、自分で考えて実装しました。
