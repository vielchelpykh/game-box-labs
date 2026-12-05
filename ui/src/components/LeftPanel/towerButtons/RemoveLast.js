import styles from "./towerButtons.module.css";
import minus from "./icons/minus.svg";

function RemoveLast() {
  return (
    <button className={styles.button}>
      <img src={minus} alt="remove last element icon" />
      <span>Remove Last Element</span>
    </button>
  );
}

export default RemoveLast;
