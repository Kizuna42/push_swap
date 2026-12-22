/* libft の境界条件テスト。make test が AddressSanitizer 付きでビルドして実行する。
 * libft 側の malloc / free は -D で下の test_malloc / test_free に置き換わり、
 * 指定した回数目の確保だけを失敗させられる。 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "libft.h"

static int	g_fail_at;
static int	g_calls;
static int	g_live;
static int	g_failures;

void	*test_malloc(size_t size)
{
	void	*ptr;

	if (++g_calls == g_fail_at)
		return (NULL);
	ptr = malloc(size);
	if (ptr)
		g_live++;
	return (ptr);
}

void	test_free(void *ptr)
{
	if (ptr)
		g_live--;
	free(ptr);
}

static void	check(int ok, const char *name)
{
	if (ok)
		return ;
	g_failures++;
	printf("FAIL %s\n", name);
}

/* 終端の '\0' を持たない、ちょうど n バイトの領域を作る */
static char	*unterminated(const char *src, size_t n)
{
	char	*ptr;

	ptr = malloc(n);
	if (!ptr)
		exit(1);
	memcpy(ptr, src, n);
	return (ptr);
}

static void	test_split(void)
{
	char	**words;
	int		i;

	words = ft_split("  one two  three ", ' ');
	check(words && !strcmp(words[0], "one") && !strcmp(words[1], "two")
		&& !strcmp(words[2], "three") && !words[3], "split: words");
	i = 0;
	while (words && words[i])
		test_free(words[i++]);
	test_free(words);
	/* 1 回目は配列、2〜4 回目は各単語の確保 */
	i = 0;
	while (++i <= 4)
	{
		g_calls = 0;
		g_live = 0;
		g_fail_at = i;
		check(ft_split("one two three", ' ') == NULL, "split: returns NULL");
		check(g_calls == i, "split: stops at the failed allocation");
		check(g_live == 0, "split: frees every word");
	}
	g_fail_at = 0;
}

static void	check_substr(unsigned int start, size_t len, const char *expected)
{
	char	*result;

	result = ft_substr("hello", start, len);
	check(result && !strcmp(result, expected), "substr");
	test_free(result);
}

static void	test_substr(void)
{
	check_substr(1, 3, "ell");
	check_substr(1, 4, "ello");
	check_substr(1, 5, "ello");
	check_substr(5, 1, "");
	check_substr(6, 1, "");
	/* start + len が size_t を一周する */
	check_substr(1, SIZE_MAX, "ello");
	check_substr(3, SIZE_MAX - 1, "lo");
}

static void	test_strncmp(void)
{
	char	*a;
	char	*b;

	a = unterminated("abc", 3);
	b = unterminated("abc", 3);
	check(ft_strncmp(a, b, 3) == 0, "strncmp: n bytes are equal");
	check(ft_strncmp("abc", "abd", 2) == 0, "strncmp: stops at n");
	check(ft_strncmp("abc", "abd", 3) < 0, "strncmp: less");
	check(ft_strncmp("abc", "ab", 5) > 0, "strncmp: longer");
	check(ft_strncmp("ab", "ab", 5) == 0, "strncmp: equal strings");
	check(ft_strncmp("\200", "a", 1) > 0, "strncmp: unsigned");
	free(a);
	free(b);
}

static void	test_strnstr(void)
{
	char	*s;

	s = unterminated("abcd", 4);
	check(ft_strnstr(s, "x", 4) == NULL, "strnstr: not found");
	check(ft_strnstr(s, "de", 4) == NULL, "strnstr: match cut by len");
	check(ft_strnstr(s, "cd", 4) == s + 2, "strnstr: match ends at len");
	check(ft_strnstr(s, "cd", 3) == NULL, "strnstr: match crosses len");
	check(ft_strnstr(s, "", 4) == s, "strnstr: empty needle");
	check(ft_strnstr("ab", "bc", 10) == NULL, "strnstr: short haystack");
	free(s);
}

int	main(void)
{
	test_split();
	test_substr();
	test_strncmp();
	test_strnstr();
	if (g_failures)
		return (1);
	printf("libft: all tests passed\n");
	return (0);
}
