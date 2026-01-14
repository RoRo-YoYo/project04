#
# gstest05.py
#
print('starting!')

s = input('enter some integer please> ')
value = int(s)

if value > 300:
{
    if value > 400:
    {
      print('made it, input was > 400')
    }
    else:
    {
      print("300..400")
    }

    if value == 301:
    {
      print('humm, 301...')
    }

    value = value + 1

    if value == 301:
    {
      print('oops, something is wrong, this cannot be...')
    }
    else:
    {
      print('correct, not 301!')
    }

    value = value + 1
}

print('all done!')
