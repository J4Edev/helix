void shell()
{

    print("MYOS> ");


    while(1)
    {

        char command[100];

        int i = 0;


        while(1)
        {

            unsigned char key = read_keyboard();

            char c = keyboard_map(key);


            if(c == '\n')
            {
                command[i] = 0;
                break;
            }


            if(c)
            {
                command[i] = c;
                i++;

                put_char(c);
            }

        }


        if(strcmp(command,"help") == 0)
        {
            print("Commands:");
            newline();

            print("help");
            newline();

            print("clear");

        }


        else if(strcmp(command,"clear") == 0)
        {
            clear_screen();
        }


        else
        {
            print("Unknown command");
        }


        newline();
        print("MYOS> ");

    }

}