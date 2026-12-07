import Data.Map.Strict qualified as M
import Data.Maybe (listToMaybe)

type Pt = (Int, Int)
type Graph = M.Map Int [Int]

splitOn :: Char -> String -> [String]
splitOn c s = case break (== c) s of
    (a, []) -> [a]
    (a, _ : r) -> a : splitOn c r

parse :: String -> Graph
parse inp =
    M.fromListWith
        (++)
        [ e
        | l <- lines inp
        , not (null l)
        , let (a, _ : b) = break (== '-') l
        , let v = read a
        , w <- map read (splitOn ',' b)
        , e <- [(v, [w]), (w, [v])]
        ]

-- Walk one side of the grid, from a corner to the next corner
border :: Graph -> [Int]
border g =
    case corners of
        [] -> []
        (c : _) -> c : walk c (g M.! c)
  where
    corners = [v | (v, ws) <- M.toList g, length ws == 2]
    deg v = length (g M.! v)
    walk _ [] = []
    walk prev (v : _)
        | deg v == 2 = [v]
        | otherwise = v : walk v (nexts prev v)
    nexts prev v = [w | w <- g M.! v, deg w /= 4, w /= prev]

-- Layered multi-source BFS: each step moves one column to the right.
coords :: Graph -> M.Map Int Pt
coords g = go start (M.toList start)
  where
    start = M.fromList (zip (border g) [(0, y) | y <- [0 ..]])
    go seen [] = seen
    go seen frontier = go (M.union seen new) (M.toList new)
      where
        new =
            M.fromList
                [ (w, (x + 1, y))
                | (v, (x, y)) <- frontier
                , w <- g M.! v
                , M.notMember w seen
                ]

-- Side length of the square grid, from the node count.
side :: Graph -> Int
side g = round (sqrt (fromIntegral (M.size g) :: Double))

-- The light at the center of the grid.
middle :: Graph -> Maybe Int
middle g =
    listToMaybe
        [ v
        | (v, (x, y)) <- M.toList (coords g)
        , x == mid
        , y == mid
        ]
  where
    mid = (side g - 1) `div` 2

main :: IO ()
main = do
    g <- parse <$> getContents
    putStrLn $ maybe "no middle light" show (middle g)