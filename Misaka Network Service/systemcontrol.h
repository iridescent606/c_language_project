//ÇøÓòÅÐ¶¨
inline bool isArea(int mx, int my, int x, int y, int w, int h)
{
	if (mx > x && mx<x + w && my>y && my < y + h)
	{
		return 1;
	}
	return 0;
}
