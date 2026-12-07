module Main (main) where

import Control.Monad (forM_, unless, when)
import Control.Monad.State.Strict
import Data.Char (digitToInt, isDigit)
import Data.Maybe (mapMaybe)
import Data.Set qualified as Set
import Numeric (showOct)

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

type Visited = Set.Set Int

-- * Explore every sequence buttons with results <= 9999
explore :: [Button] -> Int -> State Visited ()
explore buttons x = do
    visited <- get

    unless (Set.member x visited) $ do
        modify' (Set.insert x)

        forM_ buttons $ \button -> do
            let y = press button x
            when (y <= 9999) $
                explore buttons y

main :: IO ()
main = do
    tokens <- words <$> getContents

    let buttons = mapMaybe parseButton tokens
        outcomes = execState (explore buttons 0) Set.empty
        answer = sum outcomes

    print answer