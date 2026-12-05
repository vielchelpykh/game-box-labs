import styles from "./towerButtons.module.css";
import refresh from "./icons/refresh.svg";

function ReplaceLast() {
  return (
    <button className={styles.button}>
      <img src={refresh} alt="refresh last element icon" />
      <span>Replace Last Element</span>
    </button>
  );
}

export default ReplaceLast;
