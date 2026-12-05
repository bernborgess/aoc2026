module Main (main) where

import Data.Char (digitToInt, isDigit)
import Data.List (foldl')
import Data.Maybe (mapMaybe)
import Data.Set qualified as Set
import Numeric (showOct)
import Text.Read (readMaybe)

-- * All button variants
data Button
    = Oct
    | Backspace
    | Multiply Int
    | Replace Char Char
    | Divide Int
    | Append Int
    deriving (Show, Eq)

-- * Interpreter for each Button
press :: Button -> Int -> Int
press Oct x = read (showOct x "")
press Backspace x =
    let rest = init (show x)
     in read (if null rest then "0" else rest)
press (Multiply n) x = x * n
press (Replace from to) x =
    read (map (\c -> if c == from then to else c) (show x))
press (Divide n) x = x `div` n
press (Append n) x = x * 10 + n

-- * Parser for each Button type
parseButton :: String -> Maybe Button
parseButton "[oct]" = Just Oct
parseButton "[bksp]" = Just Backspace
parseButton ('[' : '*' : n : ']' : [])
    | isDigit n = Just (Multiply (digitToInt n))
parseButton ('[' : from : '-' : '>' : to : ']' : [])
    | isDigit from && isDigit to = Just (Replace from to)
parseButton ('[' : '/' : n : ']' : [])
    | isDigit n = Just (Divide (digitToInt n))
parseButton ('[' : n : ']' : [])
    | isDigit n = Just (Append (digitToInt n))
parseButton _ = Nothing

-- * Explore every sequence of 3 buttons
apply :: [Button] -> Int -> Int -> Set.Set Int
apply buttons 0 x = Set.singleton x
apply buttons fuel x =
    Set.unions
        [ apply buttons (fuel - 1) (press button x)
        | button <- buttons
        ]

main :: IO ()
main = do
    tokens <- words <$> getContents

    let buttons = mapMaybe parseButton tokens
        outcomes = apply buttons 3 0
        answer = sum outcomes

    print answer