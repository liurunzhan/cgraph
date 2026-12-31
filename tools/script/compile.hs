#!/usr/bin/runhaskell

-- Date : 2022-07-01
-- A script to compile Library cgraph in Unix-like and Windows Platforms
-- gets source files iteratively from Directory src

import Control.Exception (IOException, try)
import Control.Monad (forM, forM_, when)
import Data.List (isInfixOf, isPrefixOf, isSuffixOf, sort)
import System.Directory
import System.Environment (getArgs, getProgName, lookupEnv)
import System.Exit (ExitCode(..), exitFailure)
import System.FilePath
import System.Info (os)
import System.Process

pro, inc, src, srcType, tst, lib :: FilePath
pro = "cgraph"
inc = "include"
src = "src"
srcType = "src/type"
tst = "tests"
lib = "lib"

isWindows :: Bool
isWindows = os == "mingw32"

libShared, libStatic, testExt :: FilePath
libShared = lib </> ("lib" ++ pro ++ (if isWindows then ".dll" else ".so"))
libStatic = lib </> ("lib" ++ pro ++ (if isWindows then ".lib" else ".a"))
testExt = if isWindows then ".exe" else ""

data Config = Config
  { ccWords :: [String]
  , arWords :: [String]
  , cflags :: [String]
  , csflags :: [String]
  , arflags :: [String]
  , isTcc :: Bool
  , srcFiles :: [FilePath]
  , testFiles :: [FilePath]
  }

envDefault :: String -> String -> IO String
envDefault name def = do
  value <- lookupEnv name
  return $ case value of
    Just v | not (null v) -> v
    _ -> def

listCFiles :: FilePath -> IO [FilePath]
listCFiles root = do
  exists <- doesDirectoryExist root
  if not exists
    then return []
    else sort <$> go root
  where
    go dir = do
      entries <- listDirectory dir
      fmap concat $ forM entries $ \name ->
        if "." `isPrefixOf` name
          then return []
          else do
            let full = dir </> name
            isDir <- doesDirectoryExist full
            if isDir
              then go full
              else if ".c" `isSuffixOf` name
                then do
                  isFile <- doesFileExist full
                  return (if isFile then [full] else [])
                else return []

loadConfig :: IO Config
loadConfig = do
  cc <- envDefault "CC" "cc"
  ar <- envDefault "AR" "ar"
  mode <- envDefault "MODE" "debug"
  userCflags <- envDefault "CFLAGS" ""
  csflagsEnv <- envDefault "CSFLAGS" "-shared"
  arflagsEnv <- envDefault "ARFLAGS" "-rcs"
  sourceFiles <- listCFiles src
  testFileList <- listCFiles tst
  let tcc = "tcc" `isInfixOf` cc
      modeFlags = case mode of
        "debug" -> ["-g", "-DDEBUG", "-O0"]
        "release" -> ["-O2"]
        _ -> []
      flags = ["-std=c99", "-Wall", "-pedantic", "-fPIC", "-fgnu89-inline"]
              ++ words userCflags
              ++ (if tcc then [] else ["-pedantic-errors"])
              ++ modeFlags
  return Config
    { ccWords = words cc
    , arWords = words ar
    , cflags = flags
    , csflags = words csflagsEnv
    , arflags = words arflagsEnv
    , isTcc = tcc
    , srcFiles = sourceFiles
    , testFiles = testFileList
    }

runProgram :: [String] -> [String] -> IO Bool
runProgram [] _ = return False
runProgram (exe:extra) args = do
  result <- try (rawSystem exe (extra ++ args)) :: IO (Either IOException ExitCode)
  return $ case result of
    Right ExitSuccess -> True
    _ -> False

runProgramIn :: FilePath -> [String] -> [String] -> IO Bool
runProgramIn _ [] _ = return False
runProgramIn directory (exe:extra) args = do
  result <- try action :: IO (Either IOException ExitCode)
  return $ case result of
    Right ExitSuccess -> True
    _ -> False
  where
    action = do
      (_, _, _, ph) <- createProcess (proc exe (extra ++ args))
        { cwd = Just directory
        , std_in = Inherit
        , std_out = Inherit
        , std_err = Inherit
        }
      waitForProcess ph

removeQuiet :: FilePath -> IO ()
removeQuiet path = do
  _ <- try (removeFile path) :: IO (Either IOException ())
  return ()

removeTreeQuiet :: FilePath -> IO ()
removeTreeQuiet path = do
  exists <- doesDirectoryExist path
  when exists $ do
    _ <- try (removeDirectoryRecursive path) :: IO (Either IOException ())
    return ()

buildLibrary :: Config -> IO Bool
buildLibrary cfg = do
  createDirectoryIfMissing True lib
  compiled <- compileSources (srcFiles cfg) []
  case compiled of
    Nothing -> return False
    Just objs -> do
      putStrLn ("compile " ++ libShared)
      sharedOk <- runProgram (ccWords cfg)
        (csflags cfg ++ ["-o", libShared] ++ objs ++ ["-lm"])
      if not sharedOk
        then return False
        else do
          putStrLn ("compile " ++ libStatic)
          removeQuiet libStatic
          runProgram (arWords cfg) (arflags cfg ++ [libStatic] ++ objs)
  where
    compileSources [] acc = return (Just (reverse acc))
    compileSources (file:rest) acc = do
      let obj = replaceExtension file "o"
          dep = replaceExtension file "d"
      putStrLn ("compile " ++ file ++ " to " ++ obj)
      ok <- runProgram (ccWords cfg)
        (cflags cfg ++ ["-I" ++ inc, "-I" ++ srcType, "-c", file, "-o", obj, "-MD", "-MF", dep])
      if ok then compileSources rest (obj : acc) else return Nothing

testTarget :: FilePath -> FilePath
testTarget file = dropExtension file ++ testExt

runAllTests :: Config -> IO Bool
runAllTests cfg = do
  results <- forM (testFiles cfg) $ \file -> do
    let target = testTarget file
    putStrLn ("compile " ++ file ++ " to " ++ target)
    let linkArgs =
          if isTcc cfg
            then [libStatic, "-lm"]
            else ["-L" ++ lib, "-static", "-l" ++ pro, "-lm"]
    ok <- runProgram (ccWords cfg)
      (cflags cfg ++ ["-I" ++ inc, "-I" ++ srcType, "-o", target, file] ++ linkArgs)
    return (if ok then Just target else Nothing)
  let compiled = [ target | Just target <- results ]
      compileOk = length compiled == length (testFiles cfg)
  runResults <- forM compiled $ \target -> do
    putStrLn ("test " ++ target)
    absTarget <- makeAbsolute target
    runProgramIn tst [absTarget] []
  return (compileOk && and runResults)

cleanFiles :: Config -> IO ()
cleanFiles cfg = do
  forM_ (srcFiles cfg) $ \file -> do
    let obj = replaceExtension file "o"
        dep = replaceExtension file "d"
    putStrLn ("clean " ++ obj)
    removeQuiet obj
    putStrLn ("clean " ++ dep)
    removeQuiet dep
  putStrLn ("clean " ++ libShared)
  removeQuiet libShared
  putStrLn ("clean " ++ libStatic)
  removeQuiet libStatic
  forM_ (testFiles cfg) $ \file -> do
    let target = testTarget file
    putStrLn ("clean " ++ target)
    removeQuiet target

printHelp :: String -> IO ()
printHelp program = mapM_ putStrLn
  [ program ++ " <target>"
  , "<target>: "
  , "                    compile cgraph"
  , "          all       compile cgraph"
  , "          test      test cgraph"
  , "          clean     clean all the generated files"
  , "          distclean clean all the generated files and directories"
  , "          help      commands to this program"
  ]

main :: IO ()
main = do
  args <- getArgs
  program <- getProgName
  let target = case args of
        [] -> "all"
        (first:_) -> first
  case target of
    "all" -> do
      cfg <- loadConfig
      ok <- buildLibrary cfg
      if ok then return () else exitFailure
    "test" -> do
      cfg <- loadConfig
      built <- buildLibrary cfg
      if not built
        then exitFailure
        else do
          ok <- runAllTests cfg
          if ok then return () else exitFailure
    "clean" -> do
      cfg <- loadConfig
      cleanFiles cfg
    "distclean" -> do
      cfg <- loadConfig
      cleanFiles cfg
      putStrLn ("clean " ++ lib)
      removeTreeQuiet lib
    "help" -> printHelp program
    "--help" -> printHelp program
    "-h" -> printHelp program
    other -> do
      putStrLn (other ++ " is an unsupported command")
      putStrLn ("use \"" ++ program ++ " help\" to know all supported commands")
      exitFailure
