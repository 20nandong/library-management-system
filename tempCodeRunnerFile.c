for (int i = 0; i < count; i++)
    {   for (int j = 0; j < count-i-1; j++)
        {   if (array[j] -> id > array[j + 1]->id)
            {   bk *temp = array[j];
                array[j] = array[j+1];
                array[j+1] = temp;
            }
        }
    }