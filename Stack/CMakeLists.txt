project(Stack)
set(sourcefiles Arraystack/arraystack.c Arraystack/main.c)
add_executable(Arraystack ${sourcefiles})
include_directories(C:/Users/邱mc/Desktop/formol_Data_structure/Stack/Arraystack C:/Users/邱mc/Desktop/formol_Data_structure/Stack/LinkStack) 

set(sourcefiles2 LinkStack/LinkStack.c LinkStack/main.c)
add_executable(LinkStack ${sourcefiles2})
 