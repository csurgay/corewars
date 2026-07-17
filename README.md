# corewars
Pure assembly implementation of the virus arena Corewars appeared in Scientific American.

<img width="639" height="403" alt="image" src="https://github.com/user-attachments/assets/dfaec394-671a-4df2-a379-1f8b69489e1a" />

The emergence and proliferation of computer viruses inspired A.K. Dewdney to create a very interesting game in 1984, published in Scientific American.

In this game, battle viruses, written in an assembly-like language (REDCODE), compete with each other. The winner is the one who gains control of all the memory and renders all the opponent's programs uninhabitable.

To do this, the war programs bomb each other, suffer or avoid many attacks, and go to the enemy, repair their damaged parts, multiply themselves, and leave minefields everywhere.

The game was named Core Wars, referring to the magnetic ring structure called the core of early computers, because the ARENA reserved for the battle programs resembled a large ring, where the last memory slot was continuously connected to the first.

The game quickly became so successful that the International Core Wars Society was founded, and in 1985 the first international world championship was held at the Boston Computer Museum.

It should be noted here that although the battle programs kill each other in memory, they create their own copies everywhere, but under NO circumstances can they escape the ARENA to do any harm like a malicious worm or virus. The battle programs, except for the COREWARS application, are incapable of even the SMALLEST "appearances".

## REDCODE commands

| Command | Beahviour                |
|-------|----------------------------|
| DAT B | Data, cannot execute (bombs) | 
| MOV A B | Move A to B | 
| ADD A B | A add to B | 
| SUB A B | A minus B | 
| JMP A | Jump to A | 
| JMZ A B | Jump to A if B is zero | 
| JMN A B | Ugr s to A if B is not zero | 
| DJN A B | B reduce by one, then n JMN A B | 
| CMP A B | If A=B, then jump | 
| SPL A | Control sharing between A and the next command | 


<img width="640" height="402" alt="image" src="https://github.com/user-attachments/assets/ff75b453-4544-4f9c-baed-14acfa587061" />

