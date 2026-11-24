#include "ft_malcolm.h"

void	*ft_memset(void *s, int c, size_t n)
{
	size_t			i;
	unsigned char	*arr;

	i = 0;
	arr = s;
	while (i < n)
	{
		arr[i] = (unsigned char)c;
		i++;
	}
	return (arr);
}