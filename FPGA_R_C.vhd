library IEEE;
use IEEE.std_logic_1164.all;

entity RGB_Row_Control is
Port(Row_IN : in std_logic_vector(8 downto 1);
Color_IN : in std_logic_vector(2 downto 0);
BLUE_OUT: out std_logic_vector(8 downto 1);
RED_OUT: out std_logic_vector(8 downto 1);
GREEN_OUT: out std_logic_vector(8 downto 1));
end RGB_Row_Control;

architecture Behave of RGB_Row_Control is 
begin 

	gen_rows : for i in 1 to 8 generate 
		BLUE_OUT(i) <= ROW_IN(i) and Color_IN(2);
		RED_OUT(i) <= ROW_IN(i) and Color_IN(1);
		GREEN_OUT(i) <= ROW_IN(i) and Color_IN(0);
	end generate; 
end Behave;
		
