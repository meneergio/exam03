#include "get_next_line.h"

// stringcharacter zoekt een karakter in een string en geeft pointer terug
char *ft_strchr(char *s, int c)
{
    int i = 0;
    while (s[i])
	{
		if (s[i] == c)
			return (s + i);
		i++;
	}
	if (c == '\0')
		return (s + i);
    else
        return (NULL);
}

//kopieert n bytes van src nar dest
void *ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t	i;

	if (!dest || !src)
		return (NULL);
	
	i = 0;
    while (i < n)
	{
        ((char *)dest)[i] = ((char *)src)[i];
		i++;
	}
    return (dest);
}

// meet de lengte van een string
size_t ft_strlen(char *s)
{
    size_t ret = 0;

	if (!s) 
		return (0);
    while(*s)
    {
        s++;
        ret++;
    }
    return(ret);
}

// Neemt een string (*s1), plakt er size2 bytes van s2 achter, 
// en update s1 met het nieuwe geheel.
int str_append_mem(char **s1, char *s2, size_t size2)
{
    size_t size1 = ft_strlen(*s1);
    char *tmp = malloc(size2 + size1 + 1);

	if (!tmp)
		return (0);
	if (*s1)
		ft_memcpy(tmp, *s1, size1);
    ft_memcpy(tmp + size1, s2, size2);
    tmp[size1 + size2] = '\0';
    free(*s1);
    *s1 = tmp;
    return (1);
}

// Plakt twee strings samen
int str_append_str(char **s1, char **s2)
{
    return(str_append_mem(s1, *s2, ft_strlen(*s2)));
}

// Kopieert memory (veilig bij overlap, kopieert dan van achter naar voor)
void *ft_memmove(void *dest, const void *src, size_t n)
{
	size_t	i;

	if (!dest && !src)
		return (NULL);

    if(dest < src)
        return (ft_memcpy(dest, src, n));

    i = n;
    while (i > 0)
    {
		i--;
        ((char *)dest)[i] = ((char *)src)[i];
    }
    return (dest);
}

char *get_next_line(int fd)
{
	static char b[BUFFER_SIZE + 1]; // is static om buffer b te onthouden voor volgende aanroep gnl (+1 is voor '\0')
    char        *ret; 				// pointer naar groeiende regel
    char        *tmp;				// pointer naar newline
    int         read_ret;			// hoeveel bytes heeft de computer gelezen?

    if (fd < 0 || BUFFER_SIZE <= 0)
        return (NULL);
    ret = NULL;
    tmp = ft_strchr(b, '\n'); 		// staat er in buffer b nog een newline van de vorige read?
    
	while (!tmp)					// lezen en plakken zolang geen '\n' gevonden
    {
		 if (b[0] && !str_append_mem(&ret, b, ft_strlen(b))) // staat er iets in buffer? plak het aan ret / bij fail opruimen
            return (free(ret), NULL);

		read_ret = read(fd, b, BUFFER_SIZE);				// leest max BUFFER_SIZE bytes uit bestand waar fd naar wijst en kopieert ze naar buffer b
															// geeft aantal gelezen bytes terug (int read_ret), 
															// of 0 bij EOF of -1 bij leesfout
		
		if (read_ret < 0)									// leesfout, free wat we al hadden en geef NULL terug
			return (free(ret), NULL);

		if (read_ret == 0)									// end of file (EOF) is bereikt
		{
			b[0] = '\0';									// maak buffer leeg voor volgende calls
			if (!ret || !*ret)								// is geen data gelezen in geen enkele loop? free en geef NULL terug
				return (free(ret), NULL);
			return (ret);									// wel iets gelezen meer geen '\n' meer? geef laatste stukje tekst (ret) terug
		}

		b[read_ret] = '\0';									// '\0' handmatig na buffer plaatsen, om de string geldig te maken
		tmp = ft_strchr(b, '\n');							// check of er een '\n' in de gelezen data zit? zoja, stop de loop
	}

	if (!str_append_mem(&ret, b, tmp -b + 1))				// newline gevonden? plak alles van begin van de buffer tot en met de '\n' aan regel (ret) 
															// lengte is positie newline (tmp) - start_buffer (b) + 1 voor de '\n' zelf
		return (free(ret), NULL);							// opruimen bij fail

	ft_memmove(b, tmp + 1, ft_strlen(tmp + 1) + 1);			// alles wat na de '\n' staat, verschuiven naar begin van buffer b, de + 1 op het eind is om de '\0, mee verhuizen
															// b is static, dus wordt onthouden voor volgende aanroep van get_next_line
	return (ret);
}
