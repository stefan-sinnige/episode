# Handle the 'fake' 
#
#       #ifdef  INTERNAL 
#       ...
#       #else /* INTERNAL */  
#       ...
#       #endif /* INTERNAL */

{
    if (index($0, "#ifdef INTERNAL") != 0) {
        skip = 1
        getline
        do {
            if (index($0, "#else /* INTERNAL */") != 0) {
                getline
                skip = 0
            }
            else {
                if (index($0, "#endif /* INTERNAL */") != 0) {
                    getline
                    break
                }
            }
            if (skip == 0) {
                print $0
            }
        } while (getline)
    }
    print $0
}
