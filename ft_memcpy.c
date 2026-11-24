#include "ft_malcolm.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	char			*des;
	char			*sr;
	size_t			i;

	if (!dest && !src)
		return (NULL);
	des = (char *)dest;
	sr = (char *)src;
	i = 0;
	while (i < n)
	{
		des[i] = sr[i];
		i++;
	}
	return (des);
}