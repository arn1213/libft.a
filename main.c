/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arendo <arendo@student.42tokyo.jp>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 16:01:15 by arendo            #+#    #+#             */
/*   Updated: 2026/10/15 17:54:28 by arendo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "libft.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>
#include <unistd.h>
#include <fcntl.h>
#include <ctype.h>

static void	*test_lstmap(void *content)
{
	int	*result;

	if (!content)
		return (NULL);
	result = malloc(sizeof(int));
	if (!result)
		return (NULL);
	*result = *(int *)content * 2;
	return (result);
}

static void	test_lstiter_increment(void *content)
{
	if (content)
		(*(int *)content)++;
}

static void	test_striteri(unsigned int i, char *c)
{
	*c = *c + i;
}

static char	test_strmapi(unsigned int i, char c)
{
	return (c + i);
}

int	main(void)
{
	// ft_atoi
	{
		printf("ft_atoi : positive|%d\n", ft_atoi("123") == atoi("123"));
		printf("ft_atoi : negative|%d\n", ft_atoi("-42") == atoi("-42"));
		printf("ft_atoi : whitespace|%d\n", ft_atoi("  \t\n-42") == atoi("  \t\n-42"));
		printf("ft_atoi : plus|%d\n", ft_atoi("+123") == atoi("+123"));
		printf("ft_atoi : leading_zero|%d\n", ft_atoi("000123") == atoi("000123"));
		printf("ft_atoi : trailing_char|%d\n", ft_atoi("123abc") == atoi("123abc"));
		printf("ft_atoi : invalid|%d\n", ft_atoi("abc123") == atoi("abc123"));
		printf("ft_atoi : empty|%d\n", ft_atoi("") == atoi(""));
		printf("ft_atoi : INT_MAX|%d\n", ft_atoi("2147483647") == atoi("2147483647"));
		printf("ft_atoi : INT_MIN|%d\n", ft_atoi("-2147483648") == atoi("-2147483648"));
	}

	// ft_bzero
	{
		char a[6] = "hello";
		char b[6] = "hello";
		char c[6] = "hello";
		char d[6] = "hello";

		ft_bzero(a, 6);
		printf("ft_bzero : all_zero|%d\n",
			memcmp(a, "\0\0\0\0\0\0", 6) == 0);

		ft_bzero(b, 3);
		printf("ft_bzero : partial|%d\n",
			memcmp(b, "\0\0\0lo", 6) == 0);

		ft_bzero(c, 0);
		printf("ft_bzero : zero_length|%d\n",
			memcmp(c, "hello", 6) == 0);

		ft_bzero(d + 2, 2);
		printf("ft_bzero : offset|%d\n",
			memcmp(d, "he\0\0o", 6) == 0);

		ft_bzero(NULL, 0);
		printf("ft_bzero : null_zero|%d\n", 1);
	}

	// ft_calloc
	{
		int				*p;
		void			*a;
		void			*b;
		unsigned char	*c;
		size_t			i;
		int				ok;

		p = ft_calloc(5, sizeof(int));
		printf("ft_calloc : normal|%d\n",
			p != NULL && p[0] == 0 && p[4] == 0);
		free(p);

		a = ft_calloc(0, 10);
		printf("ft_calloc : zero_size|%d\n", a != NULL);
		free(a);

		b = ft_calloc(SIZE_MAX, 2);
		printf("ft_calloc : overflow|%d\n", b == NULL);
		free(b);

		c = ft_calloc(100, 1);
		ok = (c != NULL);
		i = 0;
		while (c && i < 100)
		{
			if (c[i] != 0)
				ok = 0;
			i++;
		}
		printf("ft_calloc : all_zero|%d\n", ok);
		free(c);
	}

	// ft_isalnum
	{
		printf("ft_isalnum : uppercase|%d\n", ft_isalnum('A') != 0 && ft_isalnum('Z') != 0);
		printf("ft_isalnum : lowercase|%d\n", ft_isalnum('a') != 0 && ft_isalnum('z') != 0);
		printf("ft_isalnum : digit|%d\n", ft_isalnum('0') != 0 && ft_isalnum('9') != 0);
		printf("ft_isalnum : symbol|%d\n", ft_isalnum('@') == 0 && ft_isalnum('[') == 0);
		printf("ft_isalnum : space|%d\n", ft_isalnum(' ') == 0);
		printf("ft_isalnum : out_of_range|%d\n", ft_isalnum(-1) == 0 && ft_isalnum(128) == 0);
	}

	// ft_itoa
	{
		char *s;

		s = ft_itoa(123);
		printf("ft_itoa : positive|%d\n", s && strcmp(s, "123") == 0);
		free(s);

		s = ft_itoa(-42);
		printf("ft_itoa : negative|%d\n", s && strcmp(s, "-42") == 0);
		free(s);

		s = ft_itoa(0);
		printf("ft_itoa : zero|%d\n", s && strcmp(s, "0") == 0);
		free(s);

		s = ft_itoa(INT_MAX);
		printf("ft_itoa : INT_MAX|%d\n", s && strcmp(s, "2147483647") == 0);
		free(s);

		s = ft_itoa(INT_MIN);
		printf("ft_itoa : INT_MIN|%d\n", s && strcmp(s, "-2147483648") == 0);
		free(s);
	}

	// ft_lstadd_back
	{
		t_list *head = NULL;
		t_list *a = ft_lstnew("A");
		t_list *b = ft_lstnew("B");
		t_list *c = ft_lstnew("C");
		t_list *d = ft_lstnew("D");

		if (a && b && c && d)
		{
			ft_lstadd_back(&head, a);
			printf("ft_lstadd_back : empty|%d\n",
				head == a);

			ft_lstadd_back(&head, b);
			printf("ft_lstadd_back : append|%d\n",
				head->next == b && b->next == NULL);

			c->next = d;
			ft_lstadd_back(&head, c);
			printf("ft_lstadd_back : chain|%d\n",
				b->next == c && c->next == d && d->next == NULL);
		}
		else
		{
			printf("ft_lstadd_back : empty|0\n");
			printf("ft_lstadd_back : append|0\n");
			printf("ft_lstadd_back : chain|0\n");
		}
		free(d);
		free(c);
		free(b);
		free(a);
	}

	// ft_lstadd_front
	{
		t_list *head = NULL;
		t_list *a = ft_lstnew("A");
		t_list *b = ft_lstnew("B");

		if (a && b)
		{
			ft_lstadd_front(&head, a);
			printf("ft_lstadd_front : empty|%d\n",
				head == a && a->next == NULL);

			ft_lstadd_front(&head, b);
			printf("ft_lstadd_front : normal|%d\n",
				head == b && b->next == a && a->next == NULL);

			ft_lstadd_front(&head, NULL);
			ft_lstadd_front(NULL, a);
			printf("ft_lstadd_front : null|%d\n",
				head == b && b->next == a && a->next == NULL);
		}
		else
		{
			printf("ft_lstadd_front : empty|0\n");
			printf("ft_lstadd_front : normal|0\n");
			printf("ft_lstadd_front : null|0\n");
		}
		free(b);
		free(a);
	}

	// ft_lstclear
	{
		t_list	*head = NULL;
		t_list	*a;
		t_list	*b;
		t_list	*c;
		void	*content_a;
		void	*content_b;
		void	*content_c;

		content_a = malloc(10);
		content_b = malloc(10);
		a = NULL;
		b = NULL;
		if (content_a)
			a = ft_lstnew(content_a);
		if (content_b)
			b = ft_lstnew(content_b);

		if (a && b)
		{
			a->next = b;
			head = a;
			ft_lstclear(&head, free);
			printf("ft_lstclear : normal|%d\n", head == NULL);

			ft_lstclear(&head, free);
			printf("ft_lstclear : empty|%d\n", head == NULL);
		}
		else
		{
			printf("ft_lstclear : normal|0\n");
			printf("ft_lstclear : empty|0\n");
			free(content_a);
			free(content_b);
			free(a);
			free(b);
		}

		content_c = malloc(10);
		c = NULL;
		if (content_c)
			c = ft_lstnew(content_c);
		if (c)
		{
			head = c;
			ft_lstclear(&head, NULL);
			printf("ft_lstclear : null_del|%d\n", head == c);
		}
		else
			printf("ft_lstclear : null_del|0\n");

		free(content_c);
		free(c);
	}

	// ft_lstiter
	{
		int a = 10;
		int b = 20;
		t_list *head = ft_lstnew(&a);
		t_list *second = ft_lstnew(&b);

		if (head && second)
		{
			head->next = second;

			ft_lstiter(head, test_lstiter_increment);
			printf("ft_lstiter : normal|%d\n",
				a == 11 && b == 21);

			ft_lstiter(NULL, test_lstiter_increment);
			printf("ft_lstiter : empty|%d\n",
				a == 11 && b == 21);

			ft_lstiter(head, NULL);
			printf("ft_lstiter : null_func|%d\n",
				a == 11 && b == 21);
		}
		else
		{
			printf("ft_lstiter : normal|0\n");
			printf("ft_lstiter : empty|0\n");
			printf("ft_lstiter : null_func|0\n");
		}

		free(second);
		free(head);
	}

	// ft_lstlast
	{
		t_list *a = ft_lstnew("A");
		t_list *b = ft_lstnew("B");
		t_list *c = ft_lstnew("C");

		if (a && b && c)
		{
			a->next = b;
			b->next = c;

			printf("ft_lstlast : normal|%d\n",
				ft_lstlast(a) == c);

			printf("ft_lstlast : single|%d\n",
				ft_lstlast(c) == c);

			printf("ft_lstlast : empty|%d\n",
				ft_lstlast(NULL) == NULL);
		}
		else
		{
			printf("ft_lstlast : normal|0\n");
			printf("ft_lstlast : single|0\n");
			printf("ft_lstlast : empty|0\n");
		}

		free(c);
		free(b);
		free(a);
	}

	// ft_lstmap
	{
		int		a = 10;
		int		b = 20;
		t_list	*head = ft_lstnew(&a);
		t_list	*second = ft_lstnew(&b);
		t_list	*result = NULL;

		if (head && second)
		{
			head->next = second;
			result = ft_lstmap(head, test_lstmap, free);
			printf("ft_lstmap : normal|%d\n",
				result != NULL
				&& result->next != NULL
				&& result->next->next == NULL
				&& *(int *)result->content == 20
				&& *(int *)result->next->content == 40
				&& a == 10 && b == 20);
		}
		else
			printf("ft_lstmap : normal|0\n");

		printf("ft_lstmap : empty|%d\n",
			ft_lstmap(NULL, test_lstmap, free) == NULL);

		printf("ft_lstmap : null_func|%d\n",
			ft_lstmap(head, NULL, free) == NULL
			&& ft_lstmap(head, test_lstmap, NULL) == NULL);

		ft_lstclear(&result, free);
		free(second);
		free(head);
	}
		
	// ft_lstnew
	{
		int		num = 42;
		t_list	*a;
		t_list	*b;

		a = ft_lstnew(&num);
		printf("ft_lstnew : normal|%d\n",
			a != NULL && a->content == &num && a->next == NULL);
		free(a);

		b = ft_lstnew(NULL);
		printf("ft_lstnew : null_content|%d\n",
			b != NULL && b->content == NULL && b->next == NULL);
		free(b);
	}

	// ft_lstsize
	{
		t_list *a = ft_lstnew("A");
		t_list *b = ft_lstnew("B");
		t_list *c = ft_lstnew("C");

		printf("ft_lstsize : empty|%d\n",
			ft_lstsize(NULL) == 0);

		if (a && b && c)
		{
			printf("ft_lstsize : single|%d\n",
				ft_lstsize(a) == 1);

			a->next = b;
			b->next = c;
			printf("ft_lstsize : multiple|%d\n",
				ft_lstsize(a) == 3);
		}
		else
		{
			printf("ft_lstsize : single|0\n");
			printf("ft_lstsize : multiple|0\n");
		}

		free(c);
		free(b);
		free(a);
	}

	// ft_memchr
	{
		unsigned char s[] = {'A', '\0', 'B', 'A', 255};

		printf("ft_memchr : normal|%d\n",
			ft_memchr(s, 'B', 5) == memchr(s, 'B', 5));

		printf("ft_memchr : null_byte|%d\n",
			ft_memchr(s, '\0', 5) == memchr(s, '\0', 5));

		printf("ft_memchr : not_found|%d\n",
			ft_memchr(s, 'Z', 5) == NULL);

		printf("ft_memchr : boundary|%d\n",
			ft_memchr(s, 'B', 2) == NULL);

		printf("ft_memchr : unsigned_char|%d\n",
			ft_memchr(s, 255, 5) == memchr(s, 255, 5)
			&& ft_memchr(s, 300, 5) == memchr(s, 300, 5));
	}

	// ft_memcmp
	{
		unsigned char a[] = {10, 20, 30, 40};
		unsigned char b[] = {10, 25, 30, 40};
		unsigned char c[] = {'A', '\0', 'B'};
		unsigned char d[] = {'A', '\0', 'C'};

		printf("ft_memcmp : equal|%d\n",
			ft_memcmp(a, a, 4) == 0);

		printf("ft_memcmp : difference|%d\n",
			ft_memcmp(a, b, 4) < 0
			&& ft_memcmp(b, a, 4) > 0);

		printf("ft_memcmp : null_byte|%d\n",
			ft_memcmp(c, d, 3) < 0
			&& ft_memcmp(c, d, 2) == 0);

		printf("ft_memcmp : zero_length|%d\n",
			ft_memcmp(a, b, 0) == 0);
	}

	// ft_memcpy
	{
		char src[] = "hello";
		char dest[10] = {0};
		char expected[10] = {0};

		memcpy(expected, src, 5);
		printf("ft_memcpy : normal|%d\n",
			ft_memcpy(dest, src, 5) == dest
			&& memcmp(dest, expected, 10) == 0);

		printf("ft_memcpy : zero_length|%d\n",
			ft_memcpy(dest, src, 0) == dest
			&& memcmp(dest, expected, 10) == 0);

		printf("ft_memcpy : null_zero|%d\n",
			ft_memcpy(NULL, NULL, 0) == NULL);

		// バイナリデータ
		{
			unsigned char binary_src[] = {0, 255, 128, 42};
			unsigned char binary_dest[4] = {0};
			unsigned char binary_expected[4] = {0};

			memcpy(binary_expected, binary_src, 4);
			ft_memcpy(binary_dest, binary_src, 4);
			printf("ft_memcpy : binary|%d\n",
				memcmp(binary_dest, binary_expected, 4) == 0);
		}
	}

	// ft_memmove
	{
		char a[20] = "abcdef";
		char b[20] = "abcdef";

		ft_memmove(a + 10, a, 6);
		memmove(b + 10, b, 6);
		printf("ft_memmove : normal|%d\n",
			memcmp(a, b, 20) == 0);

		ft_memmove(a + 2, a, 4);
		memmove(b + 2, b, 4);
		printf("ft_memmove : overlap_backward|%d\n",
			memcmp(a, b, 20) == 0);

		ft_memmove(a, a + 2, 4);
		memmove(b, b + 2, 4);
		printf("ft_memmove : overlap_forward|%d\n",
			memcmp(a, b, 20) == 0);
		printf("ft_memmove : zero_length|%d\n",
			ft_memmove(a, b, 0) == a);

		printf("ft_memmove : same_pointer|%d\n",
			ft_memmove(a, a, 6) == a);
	}

	// ft_memset
	{
		unsigned char	a[10];
		unsigned char	b[10];
		unsigned char	c[5] = {1, 2, 3, 4, 5};

		memset(a, 'A', 10);
		ft_memset(b, 'A', 10);
		printf("ft_memset : normal|%d\n",
			memcmp(a, b, 10) == 0);

		ft_memset(c, 0, 3);
		printf("ft_memset : partial|%d\n",
			c[0] == 0 && c[1] == 0 && c[2] == 0
			&& c[3] == 4 && c[4] == 5);

		printf("ft_memset : zero_length|%d\n",
			ft_memset(c, 'X', 0) == c
			&& c[3] == 4 && c[4] == 5);

		ft_memset(b, 300, 10);
		printf("ft_memset : unsigned_char|%d\n",
			b[0] == 44 && b[9] == 44);
	}

	// ft_putchar_fd
	{
		int fd;
		char c = 0;

		fd = open("test.tmp", O_RDWR | O_CREAT | O_TRUNC, 0600);
		if (fd >= 0)
		{
			ft_putchar_fd('A', fd);
			lseek(fd, 0, SEEK_SET);//先頭に戻す
			read(fd, &c, 1);
		}
		printf("ft_putchar_fd : normal|%d\n",
			fd >= 0 && c == 'A');
		if (fd >= 0)
			close(fd);
		unlink("test.tmp"); //testファイル削除
	}

	// ft_putendl_fd
	{
		int		fd;
		char	buf[10] = {0};

		fd = open("test.tmp", O_RDWR | O_CREAT | O_TRUNC, 0600);
		if (fd >= 0)
		{
			ft_putendl_fd("hello", fd);
			lseek(fd, 0, SEEK_SET);
			read(fd, buf, 6);
		}
		printf("ft_putendl_fd : normal|%d\n",
			fd >= 0 && memcmp(buf, "hello\n", 6) == 0);
		if (fd >= 0)
			close(fd);
		unlink("test.tmp");
	}

	// ft_putnbr_fd
	{
		int fd;
		char buf[30] = {0};

		fd = open("test.tmp", O_RDWR | O_CREAT | O_TRUNC, 0600);
		if (fd >= 0)
		{
			ft_putnbr_fd(123, fd);
			ft_putnbr_fd(-42, fd);
			ft_putnbr_fd(INT_MIN, fd);
			lseek(fd, 0, SEEK_SET);
		}
		printf("ft_putnbr_fd : normal|%d\n",
			fd >= 0
			&& read(fd, buf, sizeof(buf)) == (ssize_t)(sizeof("123-42-2147483648") - 1)
			&& memcmp(buf, "123-42-2147483648", sizeof("123-42-2147483648") - 1) == 0);
		if (fd >= 0)
			close(fd);
		unlink("test.tmp");
	}

	// ft_putstr_fd
	{
		int		fd;
		char	buf[10] = {0};

		fd = open("test.tmp", O_RDWR | O_CREAT | O_TRUNC, 0600);
		if (fd >= 0)
		{
			ft_putstr_fd("hello", fd);
			lseek(fd, 0, SEEK_SET);
		}
		printf("ft_putstr_fd : normal|%d\n",
			fd >= 0
			&& read(fd, buf, 5) == 5
			&& memcmp(buf, "hello", 5) == 0);
		if (fd >= 0)
			close(fd);
		unlink("test.tmp");
	}

	// ft_strchr
	{
		char s[] = "banana";

		printf("ft_strchr : normal|%d\n",
			ft_strchr(s, 'a') == strchr(s, 'a'));

		printf("ft_strchr : not_found|%d\n",
			ft_strchr(s, 'z') == NULL);

		printf("ft_strchr : null_char|%d\n",
			ft_strchr(s, '\0') == s + strlen(s));

		printf("ft_strchr : first_char|%d\n",
			ft_strchr(s, 'b') == s);
	}

	// ft_split
	{
		char	**r;
		int		ok;
		int		i;

		// 通常ケース
		r = ft_split("hello,world,42", ',');
		ok = r && r[0] && r[1] && r[2]
			&& !r[3]
			&& strcmp(r[0], "hello") == 0
			&& strcmp(r[1], "world") == 0
			&& strcmp(r[2], "42") == 0;
		printf("ft_split : normal|%d\n", ok);
		if (r)
		{
			i = 0;
			while (r[i])
				free(r[i++]);
			free(r);
		}

		// 連続する区切り文字
		r = ft_split("a,,,b", ',');
		ok = r && r[0] && r[1] && !r[2]
			&& strcmp(r[0], "a") == 0
			&& strcmp(r[1], "b") == 0;
		printf("ft_split : consecutive|%d\n", ok);
		if (r)
		{
			i = 0;
			while (r[i])
				free(r[i++]);
			free(r);
		}

		// 先頭・末尾の区切り文字
		r = ft_split(",,abc,,", ',');
		ok = r && r[0] && !r[1]
			&& strcmp(r[0], "abc") == 0;
		printf("ft_split : edges|%d\n", ok);
		if (r)
		{
			i = 0;
			while (r[i])
				free(r[i++]);
			free(r);
		}

		// 空文字列
		r = ft_split("", ',');
		printf("ft_split : empty|%d\n", r && r[0] == NULL);
		free(r);

		// 区切り文字なし
		r = ft_split("hello", ',');
		ok = r && r[0] && !r[1]
			&& strcmp(r[0], "hello") == 0;
		printf("ft_split : no_delimiter|%d\n", ok);
		if (r)
		{
			i = 0;
			while (r[i])
				free(r[i++]);
			free(r);
		}

		// NULL
		printf("ft_split : null|%d\n",
			ft_split(NULL, ',') == NULL);
	}

// ft_strdup
{
	char	*s;
	char	original[] = "hello";

	s = ft_strdup(original);
	printf("ft_strdup : normal|%d\n",
		s != NULL && strcmp(s, "hello") == 0);

	printf("ft_strdup : independent|%d\n",
		s != NULL && s != original);
	free(s);

	s = ft_strdup("");
	printf("ft_strdup : empty|%d\n",
		s != NULL && strcmp(s, "") == 0);
	free(s);
}

	// ft_striteri
	{
		char a[] = "aaaa";
		char b[] = "";

		ft_striteri(a, test_striteri);
		printf("ft_striteri : normal|%d\n",
			strcmp(a, "abcd") == 0);

		ft_striteri(b, test_striteri);
		printf("ft_striteri : empty|%d\n",
			strcmp(b, "") == 0);

		ft_striteri(NULL, test_striteri);
		ft_striteri(a, NULL);
		printf("ft_striteri : null|%d\n",
			strcmp(a, "abcd") == 0);
	}

	// ft_strjoin
	{
		char *s;

		s = ft_strjoin("hello", "world");
		printf("ft_strjoin : normal|%d\n",
			s != NULL && strcmp(s, "helloworld") == 0);
		free(s);

		s = ft_strjoin("", "hello");
		printf("ft_strjoin : empty|%d\n",
			s != NULL && strcmp(s, "hello") == 0);
		free(s);

		printf("ft_strjoin : null|%d\n",
			ft_strjoin(NULL, "hello") == NULL
			&& ft_strjoin("hello", NULL) == NULL);
	}

	// ft_strlcat
	{
		char a[20] = "Hello";
		char b[6] = "abc";
		char c[10] = "abcdef";
		char d[5] = "abc";

		printf("ft_strlcat : normal|%d\n",
			ft_strlcat(a, "World", 20) == 10
			&& strcmp(a, "HelloWorld") == 0);

		printf("ft_strlcat : truncate|%d\n",
			ft_strlcat(b, "WXYZ", 6) == 7
			&& strcmp(b, "abcWX") == 0);

		printf("ft_strlcat : small_size|%d\n",
			ft_strlcat(c, "XY", 3) == 5
			&& strcmp(c, "abcdef") == 0);

		printf("ft_strlcat : zero_size|%d\n",
			ft_strlcat(d, "XY", 0) == 2
			&& strcmp(d, "abc") == 0);
	}

	// ft_strlcpy
	{
		char b[5] = {0};
		char c[5] = "abc";
		char d[10] = "XXXXXXXXX";


		printf("ft_strlcpy : truncate|%d\n",
			ft_strlcpy(b, "HelloWorld", 5) == 10
			&& strcmp(b, "Hell") == 0);

		printf("ft_strlcpy : zero_size|%d\n",
			ft_strlcpy(c, "XYZ", 0) == 3
			&& strcmp(c, "abc") == 0);

		printf("ft_strlcpy : boundary|%d\n",
			ft_strlcpy(d, "abc", 10) == 3
			&& d[3] == '\0'
			&& d[4] == 'X'
			&& d[5] == 'X');
	}

	// ft_strlen
	{
		printf("ft_strlen : normal|%d\n",
			ft_strlen("hello") == 5);

		printf("ft_strlen : empty|%d\n",
			ft_strlen("") == 0);
	}

	// ft_strmapi
	{
		char	*s;

		s = ft_strmapi("aaaa", test_strmapi);
		printf("ft_strmapi : normal|%d\n",
			s != NULL && strcmp(s, "abcd") == 0);
		free(s);

		s = ft_strmapi("", test_strmapi);
		printf("ft_strmapi : empty|%d\n",
			s != NULL && strcmp(s, "") == 0);
		free(s);

		printf("ft_strmapi : null|%d\n",
			ft_strmapi(NULL, test_strmapi) == NULL
			&& ft_strmapi("hello", NULL) == NULL);
	}

	// ft_strncmp
	{
		printf("ft_strncmp : equal|%d\n",
			ft_strncmp("hello", "hello", 5) == 0);

		printf("ft_strncmp : different|%d\n",
			ft_strncmp("abc", "abd", 3) < 0);

		printf("ft_strncmp : n_limit|%d\n",
			ft_strncmp("abcX", "abcY", 3) == 0);

		printf("ft_strncmp : zero|%d\n",
			ft_strncmp("abc", "xyz", 0) == 0);

		printf("ft_strncmp : different_length|%d\n",
			ft_strncmp("abc", "abcd", 5) < 0);

		printf("ft_strncmp : unsigned_char|%d\n",
			ft_strncmp("\xff", "\x01", 1) > 0);
	}

	// ft_strnstr
	{
		char s[] = "hello world";

		printf("ft_strnstr : normal|%d\n",
			ft_strnstr(s, "world", 11) == s + 6);

		printf("ft_strnstr : not_found|%d\n",
			ft_strnstr(s, "xyz", 11) == NULL);

		printf("ft_strnstr : len_limit|%d\n",
			ft_strnstr(s, "world", 8) == NULL);

		printf("ft_strnstr : exact_len|%d\n",
			ft_strnstr(s, "world", 11) == s + 6);

		printf("ft_strnstr : empty_little|%d\n",
			ft_strnstr(s, "", 0) == s);

		printf("ft_strnstr : zero_len|%d\n",
			ft_strnstr(s, "hello", 0) == NULL);

		printf("ft_strnstr : longer_little|%d\n",
			ft_strnstr("abc", "abcdef", 3) == NULL);

		printf("ft_strnstr : first_match|%d\n",
			ft_strnstr("abcabc", "abc", 6)
			== ft_strnstr("abcabc", "", 6));
	}

	// ft_strrchr
	{
		char s[] = "banana";

		printf("ft_strrchr : normal|%d\n",
			ft_strrchr(s, 'a') == s + 5);

		printf("ft_strrchr : first_char|%d\n",
			ft_strrchr(s, 'b') == s);

		printf("ft_strrchr : not_found|%d\n",
			ft_strrchr(s, 'z') == NULL);

		printf("ft_strrchr : null_char|%d\n",
			ft_strrchr(s, '\0') == s + 6);

		printf("ft_strrchr : empty|%d\n",
			ft_strrchr("", 'a') == NULL);

		printf("ft_strrchr : unsigned_char|%d\n",
			ft_strrchr(s, 256) == s + 6);
	}

	// ft_strtrim
	{
		char *s;

		s = ft_strtrim("   hello world   ", " ");
		printf("ft_strtrim : normal|%d\n",
			s != NULL && strcmp(s, "hello world") == 0);
		free(s);

		s = ft_strtrim("abcHelloabc", "abc");
		printf("ft_strtrim : multiple_set|%d\n",
			s != NULL && strcmp(s, "Hello") == 0);
		free(s);

		s = ft_strtrim("aaaa", "a");
		printf("ft_strtrim : all_trim|%d\n",
			s != NULL && strcmp(s, "") == 0);
		free(s);

		s = ft_strtrim("", " ");
		printf("ft_strtrim : empty|%d\n",
			s != NULL && strcmp(s, "") == 0);
		free(s);

		s = ft_strtrim("hello", "");
		printf("ft_strtrim : empty_set|%d\n",
			s != NULL && strcmp(s, "hello") == 0);
		free(s);

		s = ft_strtrim("hello", "xyz");
		printf("ft_strtrim : no_trim|%d\n",
			s != NULL && strcmp(s, "hello") == 0);
		free(s);

		printf("ft_strtrim : null|%d\n",
			ft_strtrim(NULL, " ") == NULL
			&& ft_strtrim("hello", NULL) == NULL);
	}

	// ft_substr
	{
		char	*s;

		s = ft_substr("hello world", 6, 5);
		printf("ft_substr : normal|%d\n",
			s != NULL && strcmp(s, "world") == 0);
		free(s);

		s = ft_substr("hello", 2, 10);
		printf("ft_substr : len_over|%d\n",
			s != NULL && strcmp(s, "llo") == 0);
		free(s);

		s = ft_substr("hello", 10, 5);
		printf("ft_substr : start_over|%d\n",
			s != NULL && strcmp(s, "") == 0);
		free(s);

		s = ft_substr("hello", 0, 0);
		printf("ft_substr : zero_len|%d\n",
			s != NULL && strcmp(s, "") == 0);
		free(s);

		s = ft_substr("", 0, 5);
		printf("ft_substr : empty|%d\n",
			s != NULL && strcmp(s, "") == 0);
		free(s);

		s = ft_substr("hello", 0, 5);
		printf("ft_substr : full|%d\n",
			s != NULL && strcmp(s, "hello") == 0);
		free(s);

		printf("ft_substr : null|%d\n",
			ft_substr(NULL, 0, 5) == NULL);
	}

	// ft_tolower
	{
		printf("ft_tolower : uppercase|%d\n",
			ft_tolower('A') == 'a');

		printf("ft_tolower : lowercase|%d\n",
			ft_tolower('z') == 'z');

		printf("ft_tolower : digit|%d\n",
			ft_tolower('5') == '5');

		printf("ft_tolower : boundary|%d\n",
			ft_tolower('Z') == 'z');

		printf("ft_tolower : non_ascii|%d\n",
			ft_tolower(15) == tolower(15));

		printf("ft_tolower : non_ascii|%d\n",
			ft_tolower(200) == tolower(200));
	}

	// ft_toupper
	{
		printf("ft_toupper : lowercase|%d\n",
			ft_toupper('a') == 'A');

		printf("ft_toupper : uppercase|%d\n",
			ft_toupper('Z') == 'Z');

		printf("ft_toupper : digit|%d\n",
			ft_toupper('5') == '5');

		printf("ft_toupper : boundary|%d\n",
			ft_toupper('z') == 'Z');

		printf("ft_toupper : non_ascii|%d\n",
			ft_toupper(200) == toupper(200));
	}

	return (0);
}
