/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split_with_quotes.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: framiran <framiran@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 16:25:42 by framiran          #+#    #+#             */
/*   Updated: 2025/10/03 13:36:36 by framiran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	skip_quotes(const char *s, int *i, char quote)
{
	(*i)++;
	while (s[*i] && s[*i] != quote)
		(*i)++;
}

static int	count_words(const char *s, char c)
{
	int	i;
	int	count;
	int	in_word;

	i = 0;
	count = 0;
	in_word = 0;
	while (s[i])
	{
		if (!in_word && s[i] != c)
		{
			if (s[i] == '\'' || s[i] == '\"')
				skip_quotes(s, &i, s[i]);
			count++;
			in_word = 1;
		}
		else if (s[i] == c)
			in_word = 0;
		i++;
	}
	return (count);
}

void	set_in_word(char **start, int *in_word, char *s)
{
	if (*s != ' ')
	{
		if (*s != '\'' && *s != '\"')
		{
			*in_word = 1;
			*start = s;
		}
		else
		{
			*in_word = 2;
			*start = s + 1;
		}
	}
}

char	**fill_arraay(char **array, const char *s)
{
	int		i;
	int		j;
	int		in_w;
	char	*start;

	i = 0;
	j = 0;
	in_w = 0;
	start = NULL;
	while (s[i])
	{
		if (in_w == 0)
			set_in_word(&start, &in_w, (char *)&s[i]);
		else if ((in_w == 1 && s[i] == ' ')
			|| (in_w == 2 && (s[i] == '\"' || s[i] == '\'')))
		{
			copy_word(array, start, &s[i], &j);
			in_w = 0;
		}
		i++;
	}
	if (in_w)
		copy_word(array, start, &s[i], &j);
	array[j] = NULL;
	return (array);
}

char	**ft_split_with_quotes(char const *s, char c)
{
	char	**array;

	if (!s)
		return (NULL);
	array = malloc((count_words(s, c) + 1) * sizeof(char *));
	if (!array)
		return (NULL);
	return (fill_arraay(array, s));
}
