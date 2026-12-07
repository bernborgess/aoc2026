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

-- Swap x/y, flip signs, then translate.
data T = T Bool Int Int Int Int

linear :: T -> Pt -> Pt
linear (T sw sx sy _ _) (x, y) =
    let (a, b) = if sw then (y, x) else (x, y)
     in (sx * a, sy * b)

apply :: T -> Pt -> Pt
apply t@(T _ _ _ dx dy) p =
    let (a, b) = linear t p
     in (a + dx, b + dy)

-- Try each symmetry, solve the translation from the first fact,
-- and require every fact to agree
fit :: M.Map Int Pt -> [(Int, Pt)] -> Maybe T
fit cart facts@((id0, (fx, fy)) : _) =
    listToMaybe
        [ t
        | sw <- [False, True]
        , sx <- [1, -1]
        , sy <- [1, -1]
        , let (px, py) = linear (T sw sx sy 0 0) (cart M.! id0)
        , let t = T sw sx sy (fx - px) (fy - py)
        , all (\(i, p) -> apply t (cart M.! i) == p) facts
        ]
fit _ [] = Nothing

main :: IO ()
main = do
    cart <- coords . parse <$> getContents
    let facts = [(1, (47, 30)), (2, (29, 59)), (3, (56, 35))]
    case fit cart facts of
        Nothing -> putStrLn "no orientation matches the facts"
        Just t ->
            let (i, j) = apply t (cart M.! 2026)
             in putStrLn (show i ++ "," ++ show j)