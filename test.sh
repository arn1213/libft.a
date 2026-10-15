!/bin/bash

GREEN='\033[32m'
RED='\033[31m'
RESET='\033[0m'

passed=0
failed=0

cc -Wall -Wextra -Werror  main.c libft.a -o test

#コンパイル成功チェック        $?直線に実行したコマンドの終了ステータス | -ne 等しくない
if [ $? -ne 0 ]; then
    echo "Compile error"
    exit 1
fi

./test > result.txt
status=$?

#result.txtから成功失敗判定 readで一行ずつ読み込む　IFS 区切り文字　| name resultにパース
while IFS='|' read name result
do
	if [ "$result" = "1" ]; then
		printf "${GREEN}[OK]${RESET} %s\n" "$name"
		passed=$((passed + 1))
	else
		printf "${RED}[NG]${RESET} %s\n" "$name"
		failed=$((failed + 1))
	fi
done < result.txt

#プログラムが正常に終了されたか
if [ "$status" -ne 0 ]; then
	printf "${RED}[RUNTIME ERROR]${RESET}\n"
	failed=$((failed + 1))
fi

printf "\n==============================\n"
printf "          TEST RESULTS\n"
printf "\n==============================\n"
printf "Total  : %d\n ""$((passed + failed))"
printf "${GREEN}Passed : %d${RESET}\n" "$passed"
printf "${RED}Failed : %d${RESET}\n" "$failed"
printf "==========================\n"

rm -f test result.txt

#終了判定 failedがゼロでない,またはpassedがゼロと等しいならexit 1
if [ "$failed" -ne 0 ] || [ "$passed" -eq 0 ]; then
	exit 1
fi
