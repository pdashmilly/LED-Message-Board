library IEEE;
use IEEE.std_logic_1164.all;

entity RGB_Row_Control_Test is
end RGB_Row_Control_Test;

architecture Behave of RGB_Row_Control_Test is 

	component RGB_Row_Control is 
		port(Row_IN : in std_logic_vector(8 downto 1) := (others => '0');
                     Color_IN : in std_logic_vector(2 downto 0) := (others => '0');
	             BLUE_OUT : out std_logic_vector(8 downto 1);
	             RED_OUT : out std_logic_vector(8 downto 1);
	             GREEN_OUT : out std_logic_vector(8 downto 1));
		end component;
	
	signal Row_IN : std_logic_vector(8 downto 1) := (others => '0');
	signal Color_IN : std_logic_vector(2 downto 0) := (others => '0');
	signal BLUE_OUT : std_logic_vector(8 downto 1);
	signal RED_OUT : std_logic_vector(8 downto 1);
	signal GREEN_OUT : std_logic_vector(8 downto 1);

begin 
	
	utt: RGB_Row_Control port map (ROW_IN, COLOR_IN, BLUE_OUT, RED_OUT, GREEN_OUT);
	Stim_proc: process
	begin 
		--- All OFF
		Row_IN <= "00000000";
		Color_IN <= "000";
		wait for 100 ns;
		
		--- TEST CASE #1: ROW 1 Red
		Row_IN <= "00000001";
		Color_IN <= "010";
		wait for 100 ns;

		--- TEST CASE #2: ROW 2 Blue 
		Row_IN <= "00000010";
		Color_IN <= "100";
		Wait for 100 ns;

		--- TEST CASE #3: ROW 3 Green 
		Row_IN <= "00000100";
		Color_IN <= "001";
		Wait for 100 ns;

		--- TEST CASE #4: ROW 4 White 
		Row_IN <= "00001000";
		Color_IN <= "111";
		Wait for 100 ns;

		--- Back to OFF
		Row_IN <= "00000000";
		Color_IN <= "000";
		Wait for 100 ns;
		wait;
	end process;
end Behave;